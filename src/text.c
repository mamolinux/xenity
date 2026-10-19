/*
 * text.c
 *
 * Copyright (C) 2002 Sun Microsystems, Inc.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the
 * Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 *
 * Authors: Glynn Foster <glynn.foster@sun.com>
 */

#include "config.h"

#include "util.h"
#include "xenity.h"
#include <gio/gio.h>


static XenityTextData *zen_text_data;

static void xenity_text_dialog_response (
	GtkWidget *widget, int response, gpointer data);
static void xenity_text_toggle_button (GtkToggleButton *button, gpointer data);


static gboolean
xenity_text_handle_stdin (
	GIOChannel *channel, GIOCondition condition, gpointer data) {
	static GtkTextBuffer *buffer;
	static GtkTextView *text_view;
	gchar buf[1024];

	gsize len;

	text_view = GTK_TEXT_VIEW (data);
	buffer = gtk_text_view_get_buffer (text_view);

	if ((condition & G_IO_IN) || (condition & (G_IO_IN | G_IO_HUP))) {
		GError *error = NULL;
		gint status;

		while (channel->is_readable != TRUE)
			;

		do {
			status = g_io_channel_read_chars (channel, buf, 1024, &len, &error);

			while (gtk_events_pending ())
				gtk_main_iteration ();

		} while (status == G_IO_STATUS_AGAIN);

		if (status != G_IO_STATUS_NORMAL) {
			if (error) {
				g_warning ("xenity_text_handle_stdin () : %s", error->message);
				g_error_free (error);
				error = NULL;
			}
			return FALSE;
		}

		if (len > 0) {
			GtkTextIter end;
			gchar *utftext;
			gsize localelen;
			gsize utflen;

			gtk_text_buffer_get_end_iter (buffer, &end);

			if (!g_utf8_validate (buf, len, NULL)) {
				utftext = g_convert_with_fallback (buf,
					len,
					"UTF-8",
					"ISO-8859-1",
					NULL,
					&localelen,
					&utflen,
					NULL);
				gtk_text_buffer_insert (buffer, &end, utftext, utflen);
				g_free (utftext);
			} else {
				gtk_text_buffer_insert (buffer, &end, buf, len);
			}
			if (zen_text_data->auto_scroll) {
				GtkTextMark *mark = NULL;
				mark = gtk_text_buffer_get_insert (buffer);
				if (mark != NULL)
					gtk_text_view_scroll_to_mark (
						text_view, mark, 0.0, FALSE, 0, 0);
			}
		}
	}

	return TRUE;
}

static void
xenity_text_fill_entries_from_stdin (GtkTextView *text_view) {
	GIOChannel *channel;

	channel = g_io_channel_unix_new (0);
	g_io_channel_set_encoding (channel, "UTF-8", NULL);
	g_io_channel_set_flags (channel, G_IO_FLAG_NONBLOCK, NULL);
	g_io_add_watch (
		channel, G_IO_IN | G_IO_HUP, xenity_text_handle_stdin, text_view);
}

void
xenity_text (XenityData *data, XenityTextData *text_data) {
	GtkBuilder *builder;
	GtkWidget *dialog;
	GtkWidget *ok_button;
	GtkWidget *checkbox;
	GtkWidget *cancel_button;

	GObject *text_view;
	GtkTextBuffer *text_buffer;

	zen_text_data = text_data;
	builder =
		xenity_util_load_ui_file ("xenity_text_dialog", "textbuffer1", NULL);

	if (builder == NULL) {
		data->exit_code = xenity_util_return_exit_code (XENITY_ERROR);
		return;
	}

	gtk_builder_connect_signals (builder, NULL);

	dialog =
		GTK_WIDGET (gtk_builder_get_object (builder, "xenity_text_dialog"));

	ok_button = GTK_WIDGET (
		gtk_builder_get_object (builder, "xenity_text_close_button"));
	cancel_button = GTK_WIDGET (
		gtk_builder_get_object (builder, "xenity_text_cancel_button"));
	checkbox =
		GTK_WIDGET (gtk_builder_get_object (builder, "xenity_text_checkbox"));

	g_signal_connect (G_OBJECT (dialog),
		"response",
		G_CALLBACK (xenity_text_dialog_response),
		data);

	if (data->dialog_title)
		gtk_window_set_title (GTK_WINDOW (dialog), data->dialog_title);

	xenity_util_set_window_icon (
		dialog, data->window_icon, XENITY_IMAGE_FULLPATH ("xenity-text.png"));

	gtk_dialog_set_default_response (GTK_DIALOG (dialog), GTK_RESPONSE_CLOSE);

	text_buffer = gtk_text_buffer_new (NULL);
	text_view = gtk_builder_get_object (builder, "xenity_text_view");
	gtk_text_view_set_buffer (GTK_TEXT_VIEW (text_view), text_buffer);
	gtk_text_view_set_editable (GTK_TEXT_VIEW (text_view), text_data->editable);

	if (text_data->no_wrap)
		gtk_text_view_set_wrap_mode (GTK_TEXT_VIEW (text_view), GTK_WRAP_NONE);

G_GNUC_BEGIN_IGNORE_DEPRECATIONS
	if (text_data->font) {
		PangoFontDescription *fontDesc =
			pango_font_description_from_string (text_data->font);
		gtk_widget_override_font (GTK_WIDGET (text_view), fontDesc);
	}
G_GNUC_END_IGNORE_DEPRECATIONS

	if (text_data->uri)
		xenity_util_fill_file_buffer (text_buffer, text_data->uri);
	else
		xenity_text_fill_entries_from_stdin (GTK_TEXT_VIEW (text_view));

	if (text_data->editable)
		zen_text_data->buffer = text_buffer;

	if (data->extra_label) {
		gint i = 0;
		while (data->extra_label[i] != NULL) {
			gtk_dialog_add_button (
				GTK_DIALOG (dialog), data->extra_label[i], i);
			i++;
		}
	}

	if (data->ok_label) {
		gtk_button_set_label (GTK_BUTTON (ok_button), data->ok_label);
	}

	if (data->cancel_label) {
		gtk_button_set_label (GTK_BUTTON (cancel_button), data->cancel_label);
	}

	if (text_data->checkbox) {
		gtk_widget_set_visible (GTK_WIDGET (checkbox), TRUE);
		gtk_widget_set_sensitive (GTK_WIDGET (ok_button), FALSE);
		gtk_button_set_label (GTK_BUTTON (checkbox), text_data->checkbox);

		g_signal_connect (G_OBJECT (checkbox),
			"toggled",
			G_CALLBACK (xenity_text_toggle_button),
			ok_button);
	}

	if (data->width > -1 || data->height > -1)
		gtk_window_set_default_size (
			GTK_WINDOW (dialog), data->width, data->height);
	else
		gtk_window_set_default_size (GTK_WINDOW (dialog), 300, 400);

	if (data->modal)
		gtk_window_set_modal (GTK_WINDOW (dialog), TRUE);


	xenity_util_show_dialog (dialog, data->attach);

	g_object_unref (builder);

	if (data->timeout_delay > 0) {
		g_timeout_add_seconds (data->timeout_delay,
			(GSourceFunc) xenity_util_timeout_handle,
			dialog);
	}

	gtk_main ();
}

static void
xenity_text_toggle_button (GtkToggleButton *button, gpointer data) {
	GtkWidget *ok_button = (GtkWidget *) data;
	gtk_widget_set_sensitive (
		GTK_WIDGET (ok_button), gtk_toggle_button_get_active (button));
}

static void
xenity_text_dialog_output (XenityData *zen_data) {
	if (zen_text_data->editable) {
		GtkTextIter start, end;
		gchar *text;
		gtk_text_buffer_get_bounds (zen_text_data->buffer, &start, &end);
		text =
			gtk_text_buffer_get_text (zen_text_data->buffer, &start, &end, 0);
		g_print ("%s", text);
		g_free (text);
	}
}

static void
xenity_text_dialog_response (GtkWidget *widget, int response, gpointer data) {
	XenityData *zen_data = data;

	switch (response) {
		case GTK_RESPONSE_CLOSE:
			xenity_text_dialog_output (zen_data);
			zen_data->exit_code = xenity_util_return_exit_code (XENITY_OK);
			break;

		case XENITY_TIMEOUT:
			xenity_text_dialog_output (zen_data);
			zen_data->exit_code = xenity_util_return_exit_code (XENITY_TIMEOUT);
			break;

		default:
			if (zen_data->extra_label &&
				response < g_strv_length (zen_data->extra_label))
				printf ("%s\n", zen_data->extra_label[response]);
			xenity_util_exit_code_with_data (XENITY_ESC, zen_data);
			break;
	}
	gtk_main_quit ();
}
