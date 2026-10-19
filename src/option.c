/*
 * option.h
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
 *          Lucas Rocha <lucasr@im.ufba.br>
 */

#include "config.h"

#include "option.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* General Options */
static gchar *xenity_general_dialog_title;
static gchar *xenity_general_window_icon;
static int xenity_general_width;
static int xenity_general_height;
static gchar *xenity_general_dialog_text;
static gchar *xenity_general_dialog_icon;
static gchar *xenity_general_separator;
static gboolean xenity_general_multiple;
static gboolean xenity_general_editable;
static gchar *xenity_general_uri;
static gboolean xenity_general_dialog_no_wrap;
static gboolean xenity_general_dialog_no_markup;
static gint xenity_general_timeout_delay;
static gchar *xenity_general_ok_button;
static gchar *xenity_general_cancel_button;
static gchar **xenity_general_extra_buttons;
static gboolean xenity_general_modal;
static guintptr xenity_general_attach;
static gboolean xenity_general_dialog_ellipsize;

/* Calendar Dialog Options */
static gboolean xenity_calendar_active;
static int xenity_calendar_day;
static int xenity_calendar_month;
static int xenity_calendar_year;
static gchar *xenity_calendar_date_format;

/* Entry Dialog Options */
static gboolean xenity_entry_active;
static gchar *xenity_entry_entry_text;
static gboolean xenity_entry_hide_text;

/* Error Dialog Options */
static gboolean xenity_error_active;

/* Info Dialog Options */
static gboolean xenity_info_active;

/* File Selection Dialog Options */
static gboolean xenity_file_active;
static gboolean xenity_file_directory;
static gboolean xenity_file_save;
static gboolean xenity_file_confirm_overwrite;
static gchar **xenity_file_filter;

/* List Dialog Options */
static gboolean xenity_list_active;
static gchar **xenity_list_columns;
static gboolean xenity_list_checklist;
static gboolean xenity_list_radiolist;
static gchar *xenity_list_print_column;
static gchar *xenity_list_hide_column;
static gboolean xenity_list_hide_header;
static gboolean xenity_list_imagelist;
static gboolean xenity_list_mid_search;

#ifdef HAVE_LIBNOTIFY
/* Notification Dialog Options */
static gboolean xenity_notification_active;
static gboolean xenity_notification_listen;
static gchar **xenity_notification_hints;
#endif

/* Progress Dialog Options */
static gboolean xenity_progress_active;
static int xenity_progress_percentage;
static gboolean xenity_progress_pulsate;
static gboolean xenity_progress_auto_close;
static gboolean xenity_progress_auto_kill;
static gboolean xenity_progress_no_cancel;
static gboolean xenity_progress_time_remaining;

/* Question Dialog Options */
static gboolean xenity_question_active;
static gboolean xenity_question_default_cancel;
static gboolean xenity_question_switch;

/* Text Dialog Options */
static gboolean xenity_text_active;
static gchar *xenity_text_font;
static gchar *xenity_text_checkbox;
static gboolean xenity_text_auto_scroll;

#ifdef HAVE_WEBKITGTK
static gboolean xenity_text_enable_html;
static gboolean xenity_text_no_interaction;
static gchar *xenity_text_url;
#endif

/* Warning Dialog Options */
static gboolean xenity_warning_active;

/* Scale Dialog Options */
static gboolean xenity_scale_active;
static gint xenity_scale_value;
static gint xenity_scale_min_value;
static gint xenity_scale_max_value;
static gint xenity_scale_step;
static gboolean xenity_scale_print_partial;
static gboolean xenity_scale_hide_value;

/* Color Selection Dialog Options */
static gboolean xenity_colorsel_active;
static gchar *xenity_colorsel_color;
static gboolean xenity_colorsel_show_palette;

/* Password Dialog Options */
static gboolean xenity_password_active;
static gboolean xenity_password_show_username;

/* Forms Dialog Options */
static gboolean xenity_forms_active;
static gboolean xenity_forms_show_header;
static gchar *xenity_forms_date_format;
// static gchar   *xenity_forms_hide_column;
static gchar **xenity_forms_list_values;
static gchar **xenity_forms_column_values;
static gchar **xenity_forms_combo_values;

/* Miscelaneus Options */
static gboolean xenity_misc_about;
static gboolean xenity_misc_version;

static gboolean xenity_forms_callback (const gchar *option_name,
	const gchar *value, gpointer data, GError **error);

static GOptionEntry general_options[] = {{"title",
											 '\0',
											 0,
											 G_OPTION_ARG_STRING,
											 &xenity_general_dialog_title,
											 N_ ("Set the dialog title"),
											 N_ ("TITLE")},
	{"window-icon",
		'\0',
		0,
		G_OPTION_ARG_FILENAME,
		&xenity_general_window_icon,
		N_ ("Set the window icon"),
		N_ ("ICONPATH")},
	{"width",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_general_width,
		N_ ("Set the width"),
		N_ ("WIDTH")},
	{"height",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_general_height,
		N_ ("Set the height"),
		N_ ("HEIGHT")},
	{"timeout",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_general_timeout_delay,
		N_ ("Set dialog timeout in seconds"),
		/* Timeout for closing the dialog */
		N_ ("TIMEOUT")},
	{"ok-label",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_ok_button,
		N_ ("Set the label of the OK button"),
		N_ ("TEXT")},
	{"cancel-label",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_cancel_button,
		N_ ("Set the label of the Cancel button"),
		N_ ("TEXT")},
	{"extra-button",
		'\0',
		0,
		G_OPTION_ARG_STRING_ARRAY,
		&xenity_general_extra_buttons,
		N_ ("Add an extra button"),
		N_ ("TEXT")},
	{"modal",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_modal,
		N_ ("Set the modal hint"),
		NULL},
	{"attach",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_INT,
		&xenity_general_attach,
		N_ ("Set the parent window to attach to"),
		N_ ("WINDOW")},
	{NULL}};

static GOptionEntry calendar_options[] = {{"calendar",
											  '\0',
											  G_OPTION_FLAG_IN_MAIN,
											  G_OPTION_ARG_NONE,
											  &xenity_calendar_active,
											  N_ ("Display calendar dialog"),
											  NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the dialog text"),
		N_ ("TEXT")},
	{"day",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_calendar_day,
		N_ ("Set the calendar day"),
		N_ ("DAY")},
	{"month",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_calendar_month,
		N_ ("Set the calendar month"),
		N_ ("MONTH")},
	{"year",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_calendar_year,
		N_ ("Set the calendar year"),
		N_ ("YEAR")},
	{"date-format",
		'\0',
		0,
		G_OPTION_ARG_STRING,
		&xenity_calendar_date_format,
		N_ ("Set the format for the returned date"),
		N_ ("PATTERN")},
	{NULL}};

static GOptionEntry entry_options[] = {{"entry",
										   '\0',
										   G_OPTION_FLAG_IN_MAIN,
										   G_OPTION_ARG_NONE,
										   &xenity_entry_active,
										   N_ ("Display text entry dialog"),
										   NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the dialog text"),
		N_ ("TEXT")},
	{"entry-text",
		'\0',
		0,
		G_OPTION_ARG_STRING,
		&xenity_entry_entry_text,
		N_ ("Set the entry text"),
		N_ ("TEXT")},
	{"hide-text",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_entry_hide_text,
		N_ ("Hide the entry text"),
		NULL},
	{NULL}};

static GOptionEntry error_options[] = {{"error",
										   '\0',
										   G_OPTION_FLAG_IN_MAIN,
										   G_OPTION_ARG_NONE,
										   &xenity_error_active,
										   N_ ("Display error dialog"),
										   NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the dialog text"),
		N_ ("TEXT")},
	{"icon-name",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_icon,
		N_ ("Set the dialog icon"),
		N_ ("ICON-NAME")},
	{"no-wrap",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_no_wrap,
		N_ ("Do not enable text wrapping"),
		NULL},
	{"no-markup",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_no_markup,
		N_ ("Do not enable Pango markup")},
	{"ellipsize",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_ellipsize,
		N_ ("Enable ellipsizing in the dialog text. This fixes the high window "
			"size with long texts")},
	{NULL}};

static GOptionEntry info_options[] = {{"info",
										  '\0',
										  G_OPTION_FLAG_IN_MAIN,
										  G_OPTION_ARG_NONE,
										  &xenity_info_active,
										  N_ ("Display info dialog"),
										  NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the dialog text"),
		N_ ("TEXT")},
	{"icon-name",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_icon,
		N_ ("Set the dialog icon"),
		N_ ("ICON-NAME")},
	{"no-wrap",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_no_wrap,
		N_ ("Do not enable text wrapping"),
		NULL},
	{"no-markup",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_no_markup,
		N_ ("Do not enable Pango markup")},
	{"ellipsize",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_ellipsize,
		N_ ("Enable ellipsizing in the dialog text. This fixes the high window "
			"size with long texts")},
	{NULL}};

static GOptionEntry file_selection_options[] =
	{{"file-selection",
		 '\0',
		 G_OPTION_FLAG_IN_MAIN,
		 G_OPTION_ARG_NONE,
		 &xenity_file_active,
		 N_ ("Display file selection dialog"),
		 NULL},
		{"filename",
			'\0',
			G_OPTION_FLAG_NOALIAS,
			G_OPTION_ARG_FILENAME,
			&xenity_general_uri,
			N_ ("Set the filename"),
			N_ ("FILENAME")},
		{"multiple",
			'\0',
			G_OPTION_FLAG_NOALIAS,
			G_OPTION_ARG_NONE,
			&xenity_general_multiple,
			N_ ("Allow multiple files to be selected"),
			NULL},
		{"directory",
			'\0',
			0,
			G_OPTION_ARG_NONE,
			&xenity_file_directory,
			N_ ("Activate directory-only selection"),
			NULL},
		{"save",
			'\0',
			0,
			G_OPTION_ARG_NONE,
			&xenity_file_save,
			N_ ("Activate save mode"),
			NULL},
		{"separator",
			'\0',
			G_OPTION_FLAG_NOALIAS,
			G_OPTION_ARG_STRING,
			&xenity_general_separator,
			N_ ("Set output separator character"),
			N_ ("SEPARATOR")},
		{"confirm-overwrite",
			'\0',
			0,
			G_OPTION_ARG_NONE,
			&xenity_file_confirm_overwrite,
			N_ ("Confirm file selection if filename already exists"),
			NULL},
		{
			"file-filter",
			'\0',
			0,
			G_OPTION_ARG_STRING_ARRAY,
			&xenity_file_filter,
			N_ ("Set a filename filter"),
			/* Help for file-filter argument (name and patterns for file
			   selection) */
			N_ ("NAME | PATTERN1 PATTERN2 ..."),
		},
		{NULL}};

static GOptionEntry list_options[] = {{"list",
										  '\0',
										  G_OPTION_FLAG_IN_MAIN,
										  G_OPTION_ARG_NONE,
										  &xenity_list_active,
										  N_ ("Display list dialog"),
										  NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the dialog text"),
		N_ ("TEXT")},
	{"column",
		'\0',
		0,
		G_OPTION_ARG_STRING_ARRAY,
		&xenity_list_columns,
		N_ ("Set the column header"),
		N_ ("COLUMN")},
	{"checklist",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_list_checklist,
		N_ ("Use check boxes for the first column"),
		NULL},
	{"radiolist",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_list_radiolist,
		N_ ("Use radio buttons for the first column"),
		NULL},
	{"imagelist",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_list_imagelist,
		N_ ("Use an image for the first column"),
		NULL},
	{"separator",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_separator,
		N_ ("Set output separator character"),
		N_ ("SEPARATOR")},
	{"multiple",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_multiple,
		N_ ("Allow multiple rows to be selected"),
		NULL},
	{"editable",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_editable,
		N_ ("Allow changes to text"),
		NULL},
	{"print-column",
		'\0',
		0,
		G_OPTION_ARG_STRING,
		&xenity_list_print_column,
		N_ ("Print a specific column (Default is 1. 'ALL' can be used to print "
			"all columns)"),
		/* Column index number to print out on a list dialog */
		N_ ("NUMBER")},
	{"hide-column",
		'\0',
		0,
		G_OPTION_ARG_STRING,
		&xenity_list_hide_column,
		N_ ("Hide a specific column"),
		N_ ("NUMBER")},
	{"hide-header",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_list_hide_header,
		N_ ("Hide the column headers"),
		NULL},
	{"mid-search",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_list_mid_search,
		N_ ("Change list default search function searching for text in the "
			"middle, not on the beginning"),
		NULL},
	{NULL}};

#ifdef HAVE_LIBNOTIFY
static GOptionEntry notification_options[] = {{"notification",
												  '\0',
												  G_OPTION_FLAG_IN_MAIN,
												  G_OPTION_ARG_NONE,
												  &xenity_notification_active,
												  N_ ("Display notification"),
												  NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the notification text"),
		N_ ("TEXT")},
	{"listen",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_notification_listen,
		N_ ("Listen for commands on stdin"),
		NULL},
	{"hint",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING_ARRAY,
		&xenity_notification_hints,
		N_ ("Set the notification hints"),
		N_ ("TEXT")},
	{NULL}};

#endif

static GOptionEntry progress_options[] = {
	{"progress",
		'\0',
		G_OPTION_FLAG_IN_MAIN,
		G_OPTION_ARG_NONE,
		&xenity_progress_active,
		N_ ("Display progress indication dialog"),
		NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the dialog text"),
		N_ ("TEXT")},
	{"percentage",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_progress_percentage,
		N_ ("Set initial percentage"),
		N_ ("PERCENTAGE")},
	{"pulsate",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_progress_pulsate,
		N_ ("Pulsate progress bar"),
		NULL},
	{"auto-close",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_progress_auto_close,
		/* xgettext: no-c-format */
		N_ ("Dismiss the dialog when 100% has been reached"),
		NULL},
	{"auto-kill",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_progress_auto_kill,
		N_ ("Kill parent process if Cancel button is pressed"),
		NULL},
	{"no-cancel",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_progress_no_cancel,
		N_ ("Hide Cancel button"),
		NULL},
	{"time-remaining",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_progress_time_remaining,
		/* xgettext: no-c-format */
		N_ ("Estimate when progress will reach 100%"),
		NULL},
	{NULL}};

static GOptionEntry question_options[] = {{"question",
											  '\0',
											  G_OPTION_FLAG_IN_MAIN,
											  G_OPTION_ARG_NONE,
											  &xenity_question_active,
											  N_ ("Display question dialog"),
											  NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the dialog text"),
		N_ ("TEXT")},
	{"icon-name",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_icon,
		N_ ("Set the dialog icon"),
		N_ ("ICON-NAME")},
	{"no-wrap",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_no_wrap,
		N_ ("Do not enable text wrapping"),
		NULL},
	{"no-markup",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_no_markup,
		N_ ("Do not enable Pango markup")},
	{"default-cancel",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_question_default_cancel,
		N_ ("Give Cancel button focus by default"),
		NULL},
	{"ellipsize",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_ellipsize,
		N_ ("Enable ellipsizing in the dialog text. This fixes the high window "
			"size with long texts")},
	{"switch",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_question_switch,
		N_ ("Suppress OK and Cancel buttons"),
		NULL},
	{NULL}};

static GOptionEntry text_options[] = {
	{"text-info",
		'\0',
		G_OPTION_FLAG_IN_MAIN,
		G_OPTION_ARG_NONE,
		&xenity_text_active,
		N_ ("Display text information dialog"),
		NULL},
	{"filename",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_FILENAME,
		&xenity_general_uri,
		N_ ("Open file"),
		N_ ("FILENAME")},
	{"editable",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_editable,
		N_ ("Allow changes to text"),
		NULL},
	{"font",
		'\0',
		0,
		G_OPTION_ARG_STRING,
		&xenity_text_font,
		N_ ("Set the text font"),
		N_ ("TEXT")},
	{"checkbox",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_text_checkbox,
		N_ ("Enable an I read and agree checkbox"),
		N_ ("TEXT")},
#ifdef HAVE_WEBKITGTK
	{"html",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_text_enable_html,
		N_ ("Enable HTML support"),
		NULL},
	{"no-interaction",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_text_no_interaction,
		N_ ("Do not enable user interaction with the WebView. Only works if "
			"you use --html option"),
		NULL},
	{"url",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_text_url,
		N_ ("Set an URL instead of a file. Only works if you use --html "
			"option"),
		N_ ("URL")},
#endif
	{"auto-scroll",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_text_auto_scroll,
		N_ ("Auto scroll the text to the end. Only when text is captured from "
			"stdin"),
		NULL},
	{NULL}};

static GOptionEntry warning_options[] = {{"warning",
											 '\0',
											 G_OPTION_FLAG_IN_MAIN,
											 G_OPTION_ARG_NONE,
											 &xenity_warning_active,
											 N_ ("Display warning dialog"),
											 NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the dialog text"),
		N_ ("TEXT")},
	{"icon-name",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_icon,
		N_ ("Set the dialog icon"),
		N_ ("ICON-NAME")},
	{"no-wrap",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_no_wrap,
		N_ ("Do not enable text wrapping"),
		NULL},
	{"no-markup",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_no_markup,
		N_ ("Do not enable Pango markup")},
	{"ellipsize",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_NONE,
		&xenity_general_dialog_ellipsize,
		N_ ("Enable ellipsizing in the dialog text. This fixes the high window "
			"size with long texts")},
	{NULL}};

static GOptionEntry scale_options[] = {{"scale",
										   '\0',
										   G_OPTION_FLAG_IN_MAIN,
										   G_OPTION_ARG_NONE,
										   &xenity_scale_active,
										   N_ ("Display scale dialog"),
										   NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the dialog text"),
		N_ ("TEXT")},
	{"value",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_scale_value,
		N_ ("Set initial value"),
		N_ ("VALUE")},
	{"min-value",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_scale_min_value,
		N_ ("Set minimum value"),
		N_ ("VALUE")},
	{"max-value",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_scale_max_value,
		N_ ("Set maximum value"),
		N_ ("VALUE")},
	{"step",
		'\0',
		0,
		G_OPTION_ARG_INT,
		&xenity_scale_step,
		N_ ("Set step size"),
		N_ ("VALUE")},
	{"print-partial",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_scale_print_partial,
		N_ ("Print partial values"),
		NULL},
	{"hide-value",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_scale_hide_value,
		N_ ("Hide value"),
		NULL},
	{NULL}};

static GOptionEntry forms_dialog_options[] = {{"forms",
												  '\0',
												  G_OPTION_FLAG_IN_MAIN,
												  G_OPTION_ARG_NONE,
												  &xenity_forms_active,
												  N_ ("Display forms dialog"),
												  NULL},
	{"add-entry",
		'\0',
		0,
		G_OPTION_ARG_CALLBACK,
		xenity_forms_callback,
		N_ ("Add a new Entry in forms dialog"),
		N_ ("Field name")},
	{"add-password",
		'\0',
		0,
		G_OPTION_ARG_CALLBACK,
		xenity_forms_callback,
		N_ ("Add a new Password Entry in forms dialog"),
		N_ ("Field name")},
	{"add-calendar",
		'\0',
		0,
		G_OPTION_ARG_CALLBACK,
		xenity_forms_callback,
		N_ ("Add a new Calendar in forms dialog"),
		N_ ("Calendar field name")},
	{"add-list",
		'\0',
		0,
		G_OPTION_ARG_CALLBACK,
		xenity_forms_callback,
		N_ ("Add a new List in forms dialog"),
		N_ ("List field and header name")},
	{"list-values",
		'\0',
		0,
		G_OPTION_ARG_STRING_ARRAY,
		&xenity_forms_list_values,
		N_ ("List of values for List"),
		N_ ("List of values separated by |")},
	{"column-values",
		'\0',
		0,
		G_OPTION_ARG_STRING_ARRAY,
		&xenity_forms_column_values,
		N_ ("List of values for columns"),
		N_ ("List of values separated by |")},
	{"add-combo",
		'\0',
		0,
		G_OPTION_ARG_CALLBACK,
		xenity_forms_callback,
		N_ ("Add a new combo box in forms dialog"),
		N_ ("Combo box field name")},
	{"combo-values",
		'\0',
		0,
		G_OPTION_ARG_STRING_ARRAY,
		&xenity_forms_combo_values,
		N_ ("List of values for combo box"),
		N_ ("List of values separated by |")},
	/* TODO: Implement how to hide specifc column
	 {
	   "hide-column",
	   '\0',
	   0,
	   G_OPTION_ARG_STRING,
	   &xenity_forms_hide_column,
	   N_("Hide a specific column"),
	   N_("NUMBER")
	 },*/
	{"show-header",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_forms_show_header,
		N_ ("Show the columns header"),
		NULL},
	{"text",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_dialog_text,
		N_ ("Set the dialog text"),
		N_ ("TEXT")},
	{"separator",
		'\0',
		G_OPTION_FLAG_NOALIAS,
		G_OPTION_ARG_STRING,
		&xenity_general_separator,
		N_ ("Set output separator character"),
		N_ ("SEPARATOR")},
	{"date-format",
		'\0',
		0,
		G_OPTION_ARG_STRING,
		&xenity_forms_date_format,
		N_ ("Set the format for the returned date"),
		N_ ("PATTERN")},
	{NULL}};

static GOptionEntry password_dialog_options[] = {
	{"password",
		'\0',
		G_OPTION_FLAG_IN_MAIN,
		G_OPTION_ARG_NONE,
		&xenity_password_active,
		N_ ("Display password dialog"),
		NULL},
	{"username",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_password_show_username,
		N_ ("Display the username option"),
		NULL},
	{NULL}};

static GOptionEntry color_selection_options[] = {
	{"color-selection",
		'\0',
		G_OPTION_FLAG_IN_MAIN,
		G_OPTION_ARG_NONE,
		&xenity_colorsel_active,
		N_ ("Display color selection dialog"),
		NULL},
	{"color",
		'\0',
		0,
		G_OPTION_ARG_STRING,
		&xenity_colorsel_color,
		N_ ("Set the color"),
		N_ ("VALUE")},
	{"show-palette",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_colorsel_show_palette,
		N_ ("Show the palette"),
		NULL},
	{NULL}};

static GOptionEntry miscellaneous_options[] = {{"about",
												   '\0',
												   0,
												   G_OPTION_ARG_NONE,
												   &xenity_misc_about,
												   N_ ("About xenity"),
												   NULL},
	{"version",
		'\0',
		0,
		G_OPTION_ARG_NONE,
		&xenity_misc_version,
		N_ ("Print version"),
		NULL},
	{NULL}};

static XenityParsingOptions *results;
static GOptionContext *ctx;

static void
xenity_option_init (void) {

	results = g_new0 (XenityParsingOptions, 1);

	/* Initialize the various dialog structures */
	results->mode = MODE_LAST;
	results->data = g_new0 (XenityData, 1);
	results->calendar_data = g_new0 (XenityCalendarData, 1);
	results->msg_data = g_new0 (XenityMsgData, 1);
	results->scale_data = g_new0 (XenityScaleData, 1);
	results->file_data = g_new0 (XenityFileData, 1);
	results->entry_data = g_new0 (XenityEntryData, 1);
	results->progress_data = g_new0 (XenityProgressData, 1);
	results->text_data = g_new0 (XenityTextData, 1);
	results->tree_data = g_new0 (XenityTreeData, 1);
#ifdef HAVE_LIBNOTIFY
	results->notification_data = g_new0 (XenityNotificationData, 1);
#endif
	results->color_data = g_new0 (XenityColorData, 1);
	results->password_data = g_new0 (XenityPasswordData, 1);
	results->forms_data = g_new0 (XenityFormsData, 1);
}

void
xenity_option_free (void) {
	if (xenity_general_dialog_title)
		g_free (xenity_general_dialog_title);
	if (xenity_general_window_icon)
		g_free (xenity_general_window_icon);
	if (xenity_general_dialog_text)
		g_free (xenity_general_dialog_text);
	if (xenity_general_uri)
		g_free (xenity_general_uri);
	g_free (xenity_general_separator);
	if (xenity_general_ok_button)
		g_free (xenity_general_ok_button);
	if (xenity_general_cancel_button)
		g_free (xenity_general_cancel_button);
	if (xenity_general_extra_buttons)
		g_strfreev (xenity_general_extra_buttons);

	if (xenity_calendar_date_format)
		g_free (xenity_calendar_date_format);

	if (xenity_forms_date_format)
		g_free (xenity_forms_date_format);
	if (xenity_forms_list_values)
		g_strfreev (xenity_forms_list_values);
	if (xenity_forms_combo_values)
		g_strfreev (xenity_forms_combo_values);
	if (xenity_forms_column_values)
		g_strfreev (xenity_forms_column_values);
	//  if (xenity_forms_hide_column)
	//    g_free (xenity_forms_hide_column);
	if (xenity_entry_entry_text)
		g_free (xenity_entry_entry_text);

	if (xenity_file_filter)
		g_strfreev (xenity_file_filter);

	if (xenity_list_columns)
		g_strfreev (xenity_list_columns);
	if (xenity_list_print_column)
		g_free (xenity_list_print_column);
	if (xenity_list_hide_column)
		g_free (xenity_list_hide_column);

#ifdef HAVE_LIBNOTIFY
	if (xenity_notification_hints)
		g_strfreev (xenity_notification_hints);
#endif

	if (xenity_text_font)
		g_free (xenity_text_font);
	if (xenity_text_checkbox)
		g_free (xenity_text_checkbox);

	if (xenity_colorsel_color)
		g_free (xenity_colorsel_color);

	g_option_context_free (ctx);
}

static void
xenity_option_set_dialog_mode (gboolean is_active, XenityDialogMode mode) {
	if (is_active == TRUE) {
		if (results->mode == MODE_LAST)
			results->mode = mode;
		else
			xenity_option_error (NULL, ERROR_DIALOG);
	}
}

static gchar *
xenity_option_get_name (GOptionEntry *entries, gpointer arg_data) {
	int i;

	for (i = 1; entries[i].long_name != NULL; i++) {
		if (entries[i].arg_data == arg_data)
			return (gchar *) entries[i].long_name;
	}
	return NULL;
}

/* Forms callback */
static gboolean
xenity_forms_callback (const gchar *option_name, const gchar *value,
	gpointer data, GError **error) {
	XenityFormsValue *forms_value = g_new0 (XenityFormsValue, 1);

	forms_value->option_value = g_strdup (value);

	if (g_strcmp0 (option_name, "--add-entry") == 0)
		forms_value->type = XENITY_FORMS_ENTRY;
	else if (g_strcmp0 (option_name, "--add-calendar") == 0)
		forms_value->type = XENITY_FORMS_CALENDAR;
	else if (g_strcmp0 (option_name, "--add-password") == 0)
		forms_value->type = XENITY_FORMS_PASSWORD;
	else if (g_strcmp0 (option_name, "--add-list") == 0)
		forms_value->type = XENITY_FORMS_LIST;
	else if (g_strcmp0 (option_name, "--add-combo") == 0)
		forms_value->type = XENITY_FORMS_COMBO;

	results->forms_data->list =
		g_slist_append (results->forms_data->list, forms_value);

	return TRUE;
}

/* Error callback */
static void
xenity_option_error_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_error (NULL, ERROR_SYNTAX);
}

/* Pre parse callbacks set the default option values */

static gboolean
xenity_general_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_general_dialog_title = NULL;
	xenity_general_window_icon = NULL;
	xenity_general_width = -1;
	xenity_general_height = -1;
	xenity_general_dialog_text = NULL;
	xenity_general_separator = g_strdup ("|");
	xenity_general_multiple = FALSE;
	xenity_general_editable = FALSE;
	xenity_general_uri = NULL;
	xenity_general_ok_button = NULL;
	xenity_general_cancel_button = NULL;
	xenity_general_extra_buttons = NULL;
	xenity_general_dialog_no_wrap = FALSE;
	xenity_general_dialog_no_markup = FALSE;
	xenity_general_timeout_delay = -1;
	xenity_general_modal = FALSE;
	xenity_general_attach = 0;

	return TRUE;
}

static gboolean
xenity_calendar_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_calendar_active = FALSE;
	xenity_calendar_date_format = NULL;
	xenity_calendar_day = -1;
	xenity_calendar_month = -1;
	xenity_calendar_year = -1;

	return TRUE;
}

static gboolean
xenity_entry_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_entry_active = FALSE;
	xenity_entry_entry_text = NULL;
	xenity_entry_hide_text = FALSE;

	return TRUE;
}

static gboolean
xenity_error_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_error_active = FALSE;

	return TRUE;
}

static gboolean
xenity_info_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_info_active = FALSE;

	return TRUE;
}

static gboolean
xenity_file_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_file_active = FALSE;
	xenity_file_directory = FALSE;
	xenity_file_save = FALSE;
	xenity_file_confirm_overwrite = FALSE;
	xenity_file_filter = NULL;

	return TRUE;
}

static gboolean
xenity_list_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_list_active = FALSE;
	xenity_list_columns = NULL;
	xenity_list_checklist = FALSE;
	xenity_list_radiolist = FALSE;
	xenity_list_imagelist = FALSE;
	xenity_list_hide_header = FALSE;
	xenity_list_print_column = NULL;
	xenity_list_hide_column = NULL;
	xenity_list_mid_search = FALSE;

	return TRUE;
}

#ifdef HAVE_LIBNOTIFY
static gboolean
xenity_notification_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_notification_active = FALSE;
	xenity_notification_listen = FALSE;

	return TRUE;
}
#endif

static gboolean
xenity_progress_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_progress_active = FALSE;
	xenity_progress_percentage = 0;
	xenity_progress_pulsate = FALSE;
	xenity_progress_auto_close = FALSE;
	xenity_progress_auto_kill = FALSE;
	xenity_progress_no_cancel = FALSE;
	xenity_progress_time_remaining = FALSE;
	return TRUE;
}

static gboolean
xenity_question_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_question_active = FALSE;
	xenity_question_default_cancel = FALSE;
	xenity_question_switch = FALSE;
	return TRUE;
}

static gboolean
xenity_text_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_text_active = FALSE;
	xenity_text_font = NULL;
	xenity_text_checkbox = NULL;
	xenity_text_auto_scroll = FALSE;
#ifdef HAVE_WEBKITGTK
	xenity_text_enable_html = FALSE;
	xenity_text_no_interaction = FALSE;
	xenity_text_url = NULL;
#endif
	return TRUE;
}

static gboolean
xenity_warning_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_warning_active = FALSE;

	return TRUE;
}

static gboolean
xenity_scale_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_scale_active = FALSE;
	xenity_scale_value = 0;
	xenity_scale_min_value = 0;
	xenity_scale_max_value = 100;
	xenity_scale_step = 1;
	xenity_scale_print_partial = FALSE;
	xenity_scale_hide_value = FALSE;

	return TRUE;
}

static gboolean
xenity_color_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_colorsel_active = FALSE;
	xenity_colorsel_color = NULL;
	xenity_colorsel_show_palette = FALSE;

	return TRUE;
}

static gboolean
xenity_password_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_password_active = FALSE;
	xenity_password_show_username = FALSE;

	return TRUE;
}

static gboolean
xenity_forms_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_forms_active = FALSE;
	xenity_forms_show_header = FALSE;
	xenity_forms_date_format = NULL;
	//  xenity_forms_hide_column = NULL;
	return TRUE;
}

static gboolean
xenity_misc_pre_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_misc_about = FALSE;
	xenity_misc_version = FALSE;

	return TRUE;
}

/* Post parse callbacks assign the option values to
   parsing result and makes some post condition tests */

static gboolean
xenity_general_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	results->data->dialog_title = xenity_general_dialog_title;
	results->data->window_icon = xenity_general_window_icon;
	results->data->width = xenity_general_width;
	results->data->height = xenity_general_height;
	results->data->timeout_delay = xenity_general_timeout_delay;
	results->data->ok_label = xenity_general_ok_button;
	results->data->cancel_label = xenity_general_cancel_button;
	results->data->extra_label = xenity_general_extra_buttons;
	results->data->modal = xenity_general_modal;
	results->data->attach = xenity_general_attach;

	return TRUE;
}

static gboolean
xenity_calendar_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_calendar_active, MODE_CALENDAR);

	if (results->mode == MODE_CALENDAR) {
		struct tm *t;
		time_t current_time;

		time (&current_time);
		t = localtime (&current_time);

		if (xenity_calendar_day < 0)
			xenity_calendar_day = t->tm_mday;
		if (xenity_calendar_month < 0)
			xenity_calendar_month = t->tm_mon + 1;
		if (xenity_calendar_year < 0)
			xenity_calendar_year = t->tm_year + 1900;

		results->calendar_data->dialog_text = xenity_general_dialog_text;
		results->calendar_data->day = xenity_calendar_day;
		results->calendar_data->month = xenity_calendar_month;
		results->calendar_data->year = xenity_calendar_year;

		if (xenity_calendar_date_format)
			results->calendar_data->date_format = xenity_calendar_date_format;
		else
			results->calendar_data->date_format =
				g_locale_to_utf8 (nl_langinfo (D_FMT), -1, NULL, NULL, NULL);

	} else {
		if (xenity_calendar_day > -1)
			xenity_option_error (
				xenity_option_get_name (calendar_options, &xenity_calendar_day),
				ERROR_SUPPORT);

		if (xenity_calendar_month > -1)
			xenity_option_error (xenity_option_get_name (
									 calendar_options, &xenity_calendar_month),
				ERROR_SUPPORT);

		if (xenity_calendar_year > -1)
			xenity_option_error (xenity_option_get_name (
									 calendar_options, &xenity_calendar_year),
				ERROR_SUPPORT);

		if (xenity_calendar_date_format)
			xenity_option_error (xenity_option_get_name (calendar_options,
									 &xenity_calendar_date_format),
				ERROR_SUPPORT);
	}

	return TRUE;
}

static gboolean
xenity_entry_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_entry_active, MODE_ENTRY);

	if (results->mode == MODE_ENTRY) {
		results->entry_data->dialog_text = xenity_general_dialog_text;
		results->entry_data->entry_text = xenity_entry_entry_text;
		results->entry_data->hide_text = xenity_entry_hide_text;
	} else {
		if (xenity_entry_entry_text)
			xenity_option_error (xenity_option_get_name (
									 entry_options, &xenity_entry_entry_text),
				ERROR_SUPPORT);

		if (xenity_entry_hide_text)
			xenity_option_error (
				xenity_option_get_name (entry_options, &xenity_entry_hide_text),
				ERROR_SUPPORT);
	}

	return TRUE;
}

static gboolean
xenity_error_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_error_active, MODE_ERROR);

	if (results->mode == MODE_ERROR) {
		results->msg_data->dialog_text = xenity_general_dialog_text;
		results->msg_data->dialog_icon = xenity_general_dialog_icon;
		results->msg_data->mode = XENITY_MSG_ERROR;
		results->msg_data->no_wrap = xenity_general_dialog_no_wrap;
		results->msg_data->no_markup = xenity_general_dialog_no_markup;
		results->msg_data->ellipsize = xenity_general_dialog_ellipsize;
	}

	return TRUE;
}

static gboolean
xenity_info_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_info_active, MODE_INFO);

	if (results->mode == MODE_INFO) {
		results->msg_data->dialog_text = xenity_general_dialog_text;
		results->msg_data->dialog_icon = xenity_general_dialog_icon;
		results->msg_data->mode = XENITY_MSG_INFO;
		results->msg_data->no_wrap = xenity_general_dialog_no_wrap;
		results->msg_data->no_markup = xenity_general_dialog_no_markup;
		results->msg_data->ellipsize = xenity_general_dialog_ellipsize;
	}

	return TRUE;
}

static gboolean
xenity_file_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_file_active, MODE_FILE);

	if (results->mode == MODE_FILE) {
		results->file_data->uri = xenity_general_uri;
		results->file_data->multi = xenity_general_multiple;
		results->file_data->directory = xenity_file_directory;
		results->file_data->save = xenity_file_save;
		results->file_data->confirm_overwrite = xenity_file_confirm_overwrite;
		results->file_data->separator = xenity_general_separator;
		results->file_data->filter = xenity_file_filter;
	} else {
		if (xenity_file_directory)
			xenity_option_error (xenity_option_get_name (file_selection_options,
									 &xenity_file_directory),
				ERROR_SUPPORT);

		if (xenity_file_save)
			xenity_option_error (xenity_option_get_name (
									 file_selection_options, &xenity_file_save),
				ERROR_SUPPORT);

		if (xenity_file_filter)
			xenity_option_error (xenity_option_get_name (file_selection_options,
									 &xenity_file_filter),
				ERROR_SUPPORT);
	}

	return TRUE;
}

static gboolean
xenity_list_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	int i = 0;
	gchar *column;

	xenity_option_set_dialog_mode (xenity_list_active, MODE_LIST);

	if (results->mode == MODE_LIST) {
		results->tree_data->dialog_text = xenity_general_dialog_text;

		if (xenity_list_columns) {
			column = xenity_list_columns[0];
			while (column != NULL) {
				results->tree_data->columns =
					g_slist_append (results->tree_data->columns, column);
				column = xenity_list_columns[++i];
			}
		}

		results->tree_data->checkbox = xenity_list_checklist;
		results->tree_data->radiobox = xenity_list_radiolist;
		results->tree_data->imagebox = xenity_list_imagelist;
		results->tree_data->multi = xenity_general_multiple;
		results->tree_data->editable = xenity_general_editable;
		results->tree_data->print_column = xenity_list_print_column;
		results->tree_data->hide_column = xenity_list_hide_column;
		results->tree_data->hide_header = xenity_list_hide_header;
		results->tree_data->separator = xenity_general_separator;
		results->tree_data->mid_search = xenity_list_mid_search;
	} else {
		if (xenity_list_columns)
			xenity_option_error (
				xenity_option_get_name (list_options, &xenity_list_columns),
				ERROR_SUPPORT);

		if (xenity_list_checklist)
			xenity_option_error (
				xenity_option_get_name (list_options, &xenity_list_checklist),
				ERROR_SUPPORT);

		if (xenity_list_radiolist)
			xenity_option_error (
				xenity_option_get_name (list_options, &xenity_list_radiolist),
				ERROR_SUPPORT);

		if (xenity_list_imagelist)
			xenity_option_error (
				xenity_option_get_name (list_options, &xenity_list_imagelist),
				ERROR_SUPPORT);

		if (xenity_list_print_column)
			xenity_option_error (xenity_option_get_name (
									 list_options, &xenity_list_print_column),
				ERROR_SUPPORT);

		if (xenity_list_hide_column)
			xenity_option_error (
				xenity_option_get_name (list_options, &xenity_list_hide_column),
				ERROR_SUPPORT);

		if (xenity_list_hide_header)
			xenity_option_error (
				xenity_option_get_name (list_options, &xenity_list_hide_header),
				ERROR_SUPPORT);
		if (xenity_list_mid_search)
			xenity_option_error (
				xenity_option_get_name (list_options, &xenity_list_mid_search),
				ERROR_SUPPORT);
	}

	return TRUE;
}

#ifdef HAVE_LIBNOTIFY
static gboolean
xenity_notification_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (
		xenity_notification_active, MODE_NOTIFICATION);

	if (results->mode == MODE_NOTIFICATION) {
		results->notification_data->notification_text =
			xenity_general_dialog_text;
		results->notification_data->listen = xenity_notification_listen;
		results->notification_data->notification_hints =
			xenity_notification_hints;
	} else {
		if (xenity_notification_listen)
			xenity_option_error (xenity_option_get_name (notification_options,
									 &xenity_notification_listen),
				ERROR_SUPPORT);
	}

	return TRUE;
}
#endif

static gboolean
xenity_progress_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_progress_active, MODE_PROGRESS);
	if (results->mode == MODE_PROGRESS) {
		results->progress_data->dialog_text = xenity_general_dialog_text;
		results->progress_data->pulsate = xenity_progress_pulsate;
		results->progress_data->autoclose = xenity_progress_auto_close;
		results->progress_data->autokill = xenity_progress_auto_kill;
		results->progress_data->percentage = xenity_progress_percentage;
		results->progress_data->no_cancel = xenity_progress_no_cancel;
		results->progress_data->time_remaining = xenity_progress_time_remaining;
	} else {
		if (xenity_progress_pulsate)
			xenity_option_error (xenity_option_get_name (progress_options,
									 &xenity_progress_pulsate),
				ERROR_SUPPORT);

		if (xenity_progress_percentage)
			xenity_option_error (xenity_option_get_name (progress_options,
									 &xenity_progress_percentage),
				ERROR_SUPPORT);

		if (xenity_progress_auto_close)
			xenity_option_error (xenity_option_get_name (progress_options,
									 &xenity_progress_auto_close),
				ERROR_SUPPORT);

		if (xenity_progress_auto_kill)
			xenity_option_error (xenity_option_get_name (progress_options,
									 &xenity_progress_auto_kill),
				ERROR_SUPPORT);

		if (xenity_progress_no_cancel)
			xenity_option_error (xenity_option_get_name (progress_options,
									 &xenity_progress_no_cancel),
				ERROR_SUPPORT);

		if (xenity_progress_time_remaining)
			xenity_option_error (xenity_option_get_name (progress_options,
									 &xenity_progress_time_remaining),
				ERROR_SUPPORT);
	}

	return TRUE;
}

static gboolean
xenity_question_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_question_active, MODE_QUESTION);
	if (results->mode == MODE_QUESTION) {
		results->msg_data->dialog_text = xenity_general_dialog_text;
		results->msg_data->dialog_icon = xenity_general_dialog_icon;
		if (xenity_question_switch)
			results->msg_data->mode = XENITY_MSG_SWITCH;
		else
			results->msg_data->mode = XENITY_MSG_QUESTION;
		results->msg_data->no_wrap = xenity_general_dialog_no_wrap;
		results->msg_data->no_markup = xenity_general_dialog_no_markup;
		results->msg_data->ellipsize = xenity_general_dialog_ellipsize;
		results->msg_data->default_cancel = xenity_question_default_cancel;
	}
	if (xenity_question_switch && xenity_general_extra_buttons == NULL)
		xenity_option_error (
			xenity_option_get_name (question_options, &xenity_question_switch),
			ERROR_SYNTAX);

	return TRUE;
}

static gboolean
xenity_text_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_text_active, MODE_TEXTINFO);

	if (results->mode == MODE_TEXTINFO) {
		results->text_data->uri = xenity_general_uri;
		results->text_data->editable = xenity_general_editable;
		results->text_data->no_wrap = xenity_general_dialog_no_wrap;
		results->text_data->font = xenity_text_font;
		results->text_data->checkbox = xenity_text_checkbox;
		results->text_data->auto_scroll = xenity_text_auto_scroll;
#ifdef HAVE_WEBKITGTK
		results->text_data->html = xenity_text_enable_html;
		results->text_data->no_interaction = xenity_text_no_interaction;
		results->text_data->url = xenity_text_url;
#endif
	} else {
		if (xenity_text_font)
			xenity_option_error (
				xenity_option_get_name (text_options, &xenity_text_font),
				ERROR_SUPPORT);
#ifdef HAVE_WEBKITGTK
		if (xenity_text_enable_html)
			xenity_option_error (
				xenity_option_get_name (text_options, &xenity_text_enable_html),
				ERROR_SUPPORT);
#endif
	}
	return TRUE;
}

static gboolean
xenity_warning_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_warning_active, MODE_WARNING);

	if (results->mode == MODE_WARNING) {
		results->msg_data->dialog_text = xenity_general_dialog_text;
		results->msg_data->dialog_icon = xenity_general_dialog_icon;
		results->msg_data->mode = XENITY_MSG_WARNING;
		results->msg_data->no_wrap = xenity_general_dialog_no_wrap;
		results->msg_data->no_markup = xenity_general_dialog_no_markup;
		results->msg_data->ellipsize = xenity_general_dialog_ellipsize;
	}

	return TRUE;
}

static gboolean
xenity_scale_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_scale_active, MODE_SCALE);

	if (results->mode == MODE_SCALE) {
		results->scale_data->dialog_text = xenity_general_dialog_text;
		results->scale_data->value = xenity_scale_value;
		results->scale_data->min_value = xenity_scale_min_value;
		results->scale_data->max_value = xenity_scale_max_value;
		results->scale_data->step = xenity_scale_step;
		results->scale_data->print_partial = xenity_scale_print_partial;
		results->scale_data->hide_value = xenity_scale_hide_value;
	}

	return TRUE;
}

static gboolean
xenity_color_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_colorsel_active, MODE_COLOR);

	if (results->mode == MODE_COLOR) {
		results->color_data->color = xenity_colorsel_color;
		results->color_data->show_palette = xenity_colorsel_show_palette;
	} else {
		if (xenity_colorsel_color)
			xenity_option_error (
				xenity_option_get_name (
					color_selection_options, &xenity_colorsel_color),
				ERROR_SUPPORT);

		if (xenity_colorsel_show_palette)
			xenity_option_error (
				xenity_option_get_name (
					color_selection_options, &xenity_colorsel_show_palette),
				ERROR_SUPPORT);
	}

	return TRUE;
}

static gboolean
xenity_forms_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	gchar *values;
	int i = 0;

	xenity_option_set_dialog_mode (xenity_forms_active, MODE_FORMS);
	if (results->mode == MODE_FORMS) {
		results->forms_data->dialog_text = xenity_general_dialog_text;
		results->forms_data->separator = xenity_general_separator;
		//    results->forms_data->hide_column = xenity_forms_hide_column;
		results->forms_data->show_header = xenity_forms_show_header;

		if (xenity_forms_list_values) {
			values = xenity_forms_list_values[0];
			while (values != NULL) {
				results->forms_data->list_values =
					g_slist_append (results->forms_data->list_values, values);
				values = xenity_forms_list_values[++i];
			}
		}
		if (xenity_forms_column_values) {
			i = 0;
			values = xenity_forms_column_values[0];
			while (values != NULL) {
				results->forms_data->column_values =
					g_slist_append (results->forms_data->column_values, values);
				values = xenity_forms_list_values[++i];
			}
		} else
			results->forms_data->column_values =
				g_slist_append (NULL, "column");

		if (xenity_forms_combo_values) {
			i = 0;
			values = xenity_forms_combo_values[0];
			while (values != NULL) {
				results->forms_data->combo_values =
					g_slist_append (results->forms_data->combo_values, values);
				values = xenity_forms_combo_values[++i];
			}
		}
		if (xenity_forms_date_format)
			results->forms_data->date_format = xenity_forms_date_format;
		else
			results->forms_data->date_format =
				g_locale_to_utf8 (nl_langinfo (D_FMT), -1, NULL, NULL, NULL);
	} else {
		if (xenity_forms_date_format)
			xenity_option_error (xenity_option_get_name (forms_dialog_options,
									 &xenity_forms_date_format),
				ERROR_SUPPORT);
		if (xenity_forms_list_values)
			xenity_option_error (xenity_option_get_name (forms_dialog_options,
									 &xenity_forms_list_values),
				ERROR_SUPPORT);
		//    if (xenity_forms_hide_column)
		//      xenity_option_error (xenity_option_get_name
		//      (forms_dialog_options, &xenity_forms_hide_column),
		//                          ERROR_SUPPORT);
		if (xenity_forms_column_values)
			xenity_option_error (xenity_option_get_name (forms_dialog_options,
									 &xenity_forms_column_values),
				ERROR_SUPPORT);
		if (xenity_forms_combo_values)
			xenity_option_error (xenity_option_get_name (forms_dialog_options,
									 &xenity_forms_combo_values),
				ERROR_SUPPORT);
		if (xenity_forms_show_header)
			xenity_option_error (xenity_option_get_name (forms_dialog_options,
									 &xenity_forms_show_header),
				ERROR_SUPPORT);
	}

	return TRUE;
}

static gboolean
xenity_password_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_password_active, MODE_PASSWORD);
	if (results->mode == MODE_PASSWORD) {
		results->password_data->username = xenity_password_show_username;
	} else {
		if (xenity_password_show_username)
			xenity_option_error (
				xenity_option_get_name (
					password_dialog_options, &xenity_password_show_username),
				ERROR_SUPPORT);
	}

	return TRUE;
}

static gboolean
xenity_misc_post_callback (GOptionContext *context, GOptionGroup *group,
	gpointer data, GError **error) {
	xenity_option_set_dialog_mode (xenity_misc_about, MODE_ABOUT);
	xenity_option_set_dialog_mode (xenity_misc_version, MODE_VERSION);

	return TRUE;
}

static GOptionContext *
xenity_create_context (void) {
	GOptionContext *tmp_ctx;
	GOptionGroup *a_group;

	tmp_ctx = g_option_context_new (NULL);

	/* Adds general option entries */
	a_group = g_option_group_new ("general",
		N_ ("General options"),
		N_ ("Show general options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, general_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_general_pre_callback, xenity_general_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds calendar option entries */
	a_group = g_option_group_new ("calendar",
		N_ ("Calendar options"),
		N_ ("Show calendar options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, calendar_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_calendar_pre_callback, xenity_calendar_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds entry option entries */
	a_group = g_option_group_new ("entry",
		N_ ("Text entry options"),
		N_ ("Show text entry options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, entry_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_entry_pre_callback, xenity_entry_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds error option entries */
	a_group = g_option_group_new (
		"error", N_ ("Error options"), N_ ("Show error options"), NULL, NULL);
	g_option_group_add_entries (a_group, error_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_error_pre_callback, xenity_error_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds info option entries */
	a_group = g_option_group_new (
		"info", N_ ("Info options"), N_ ("Show info options"), NULL, NULL);
	g_option_group_add_entries (a_group, info_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_info_pre_callback, xenity_info_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds file selection option entries */
	a_group = g_option_group_new ("file-selection",
		N_ ("File selection options"),
		N_ ("Show file selection options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, file_selection_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_file_pre_callback, xenity_file_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds list option entries */
	a_group = g_option_group_new (
		"list", N_ ("List options"), N_ ("Show list options"), NULL, NULL);
	g_option_group_add_entries (a_group, list_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_list_pre_callback, xenity_list_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

#ifdef HAVE_LIBNOTIFY
	/* Adds notification option entries */
	a_group = g_option_group_new ("notification",
		N_ ("Notification icon options"),
		N_ ("Show notification icon options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, notification_options);
	g_option_group_set_parse_hooks (a_group,
		xenity_notification_pre_callback,
		xenity_notification_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);
#endif

	/* Adds progress option entries */
	a_group = g_option_group_new ("progress",
		N_ ("Progress options"),
		N_ ("Show progress options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, progress_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_progress_pre_callback, xenity_progress_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds question option entries */
	a_group = g_option_group_new ("question",
		N_ ("Question options"),
		N_ ("Show question options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, question_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_question_pre_callback, xenity_question_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds warning option entries */
	a_group = g_option_group_new ("warning",
		N_ ("Warning options"),
		N_ ("Show warning options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, warning_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_warning_pre_callback, xenity_warning_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds scale option entries */
	a_group = g_option_group_new (
		"scale", N_ ("Scale options"), N_ ("Show scale options"), NULL, NULL);
	g_option_group_add_entries (a_group, scale_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_scale_pre_callback, xenity_scale_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds text option entries */
	a_group = g_option_group_new ("text-info",
		N_ ("Text information options"),
		N_ ("Show text information options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, text_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_text_pre_callback, xenity_text_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds color selection option entries */
	a_group = g_option_group_new ("color-selection",
		N_ ("Color selection options"),
		N_ ("Show color selection options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, color_selection_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_color_pre_callback, xenity_color_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds password dialog option entries */
	a_group = g_option_group_new ("password",
		N_ ("Password dialog options"),
		N_ ("Show password dialog options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, password_dialog_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_password_pre_callback, xenity_password_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds forms dialog option entries */
	a_group = g_option_group_new ("forms",
		N_ ("Forms dialog options"),
		N_ ("Show forms dialog options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, forms_dialog_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_forms_pre_callback, xenity_forms_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds misc option entries */
	a_group = g_option_group_new ("misc",
		N_ ("Miscellaneous options"),
		N_ ("Show miscellaneous options"),
		NULL,
		NULL);
	g_option_group_add_entries (a_group, miscellaneous_options);
	g_option_group_set_parse_hooks (
		a_group, xenity_misc_pre_callback, xenity_misc_post_callback);
	g_option_group_set_error_hook (a_group, xenity_option_error_callback);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Adds gtk option entries */
	a_group = gtk_get_option_group (TRUE);
	g_option_group_set_translation_domain (a_group, GETTEXT_PACKAGE);
	g_option_context_add_group (tmp_ctx, a_group);

	/* Enable help options */
	g_option_context_set_help_enabled (tmp_ctx, TRUE);
	g_option_context_set_ignore_unknown_options (tmp_ctx, FALSE);

	return tmp_ctx;
}

void
xenity_option_error (gchar *string, XenityError error) {
	switch (error) {
		case ERROR_SYNTAX:
			g_printerr (_ ("This option is not available. Please see --help "
						   "for all possible usages.\n"));
			xenity_option_free ();
			exit (-1);
		case ERROR_SUPPORT:
			g_printerr (_ ("--%s is not supported for this dialog\n"), string);
			xenity_option_free ();
			exit (-1);
		case ERROR_DIALOG:
			g_printerr (_ ("Two or more dialog options specified\n"));
			xenity_option_free ();
			exit (-1);
		default:
			return;
	}
}

XenityParsingOptions *
xenity_option_parse (gint argc, gchar **argv) {
	GError *error = NULL;

	xenity_option_init ();

	ctx = xenity_create_context ();

	g_option_context_parse (ctx, &argc, &argv, &error);

	/* Some option pointer a shared among more than one group and don't
	   have their post condition tested. This test is done here. */

	if (xenity_general_dialog_text)
		if (results->mode == MODE_ABOUT || results->mode == MODE_VERSION)
			xenity_option_error (xenity_option_get_name (calendar_options,
									 &xenity_general_dialog_text),
				ERROR_SUPPORT);

	if (strcmp (xenity_general_separator, "|") != 0)
		if (results->mode != MODE_LIST && results->mode != MODE_FILE &&
			results->mode != MODE_FORMS)
			xenity_option_error (xenity_option_get_name (
									 list_options, &xenity_general_separator),
				ERROR_SUPPORT);

	if (xenity_general_multiple)
		if (results->mode != MODE_FILE && results->mode != MODE_LIST)
			xenity_option_error (
				xenity_option_get_name (list_options, &xenity_general_multiple),
				ERROR_SUPPORT);

	if (xenity_general_editable)
		if (results->mode != MODE_TEXTINFO && results->mode != MODE_LIST)
			xenity_option_error (
				xenity_option_get_name (list_options, &xenity_general_editable),
				ERROR_SUPPORT);

	if (xenity_general_uri)
		if (results->mode != MODE_FILE && results->mode != MODE_TEXTINFO)
			xenity_option_error (
				xenity_option_get_name (text_options, &xenity_general_uri),
				ERROR_SUPPORT);

	if (xenity_general_ok_button)
		if (results->mode == MODE_FILE)
			xenity_option_error (xenity_option_get_name (general_options,
									 &xenity_general_ok_button),
				ERROR_SUPPORT);

	if (xenity_general_cancel_button)
		if (results->mode == MODE_FILE || results->mode == MODE_ERROR ||
			results->mode == MODE_WARNING || results->mode == MODE_INFO)
			xenity_option_error (xenity_option_get_name (general_options,
									 &xenity_general_cancel_button),
				ERROR_SUPPORT);

	if (xenity_general_dialog_no_wrap)
		if (results->mode != MODE_INFO && results->mode != MODE_ERROR &&
			results->mode != MODE_QUESTION && results->mode != MODE_WARNING &&
			results->mode != MODE_TEXTINFO)
			xenity_option_error (xenity_option_get_name (text_options,
									 &xenity_general_dialog_no_wrap),
				ERROR_SUPPORT);

	if (xenity_general_dialog_ellipsize)
		if (results->mode != MODE_INFO && results->mode != MODE_ERROR &&
			results->mode != MODE_QUESTION && results->mode != MODE_WARNING)
			xenity_option_error (xenity_option_get_name (text_options,
									 &xenity_general_dialog_ellipsize),
				ERROR_SUPPORT);

	return results;
}
