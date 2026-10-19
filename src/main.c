/*
 * main.c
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

#include <config.h>

#include "option.h"
#include "xenity.h"

#include <glib.h>
#include <gtk/gtk.h>
#include <langinfo.h>
#include <stdlib.h>
#ifdef HAVE_LOCALE_H
#include <locale.h>
#endif

gint
main (gint argc, gchar **argv) {
	XenityParsingOptions *results;
	gint retval;

#ifdef HAVE_LOCALE_H
	setlocale (LC_ALL, "");
#endif

	bindtextdomain (GETTEXT_PACKAGE, LOCALEDIR);
	bind_textdomain_codeset (GETTEXT_PACKAGE, "UTF-8");
	textdomain (GETTEXT_PACKAGE);

	gtk_init (&argc, &argv);

	results = xenity_option_parse (argc, argv);

	switch (results->mode) {
		case MODE_CALENDAR:
			xenity_calendar (results->data, results->calendar_data);
			break;
		case MODE_ENTRY:
			results->entry_data->data = (const gchar **) argv + 1;
			xenity_entry (results->data, results->entry_data);
			break;
		case MODE_ERROR:
		case MODE_QUESTION:
		case MODE_WARNING:
		case MODE_INFO:
			xenity_msg (results->data, results->msg_data);
			break;
		case MODE_SCALE:
			xenity_scale (results->data, results->scale_data);
			break;
		case MODE_FILE:
			xenity_fileselection (results->data, results->file_data);
			break;
		case MODE_LIST:
			results->tree_data->data = (const gchar **) argv + 1;
			xenity_tree (results->data, results->tree_data);
			break;
#ifdef HAVE_LIBNOTIFY
		case MODE_NOTIFICATION:
			xenity_notification (results->data, results->notification_data);
			break;
#endif
		case MODE_PROGRESS:
			xenity_progress (results->data, results->progress_data);
			break;
		case MODE_TEXTINFO:
			xenity_text (results->data, results->text_data);
			break;
		case MODE_COLOR:
			xenity_colorselection (results->data, results->color_data);
			break;
		case MODE_PASSWORD:
			xenity_password_dialog (results->data, results->password_data);
			break;
		case MODE_ABOUT:
			xenity_about (results->data);
			break;
		case MODE_FORMS:
			xenity_forms_dialog (results->data, results->forms_data);
			break;
		case MODE_VERSION:
			g_print ("%s\n", VERSION);
			break;
		case MODE_LAST:
			g_printerr (_ ("You must specify a dialog type. See 'xenity "
						   "--help' for details\n"));
			xenity_option_free ();
			exit (-1);
		default:
			g_assert_not_reached ();
			xenity_option_free ();
			exit (-1);
	}

	retval = results->data->exit_code;

	xenity_option_free ();

	exit (retval);
}
