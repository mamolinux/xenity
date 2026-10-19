#ifndef UTIL_H
#define UTIL_H

#include "xenity.h"
#include <gtk/gtk.h>

G_BEGIN_DECLS

#define XENITY_UI_FILE_FULLPATH XENITY_DATADIR "/xenity.ui"
#define XENITY_UI_FILE_RELATIVEPATH "./xenity.ui"

#define XENITY_IMAGE_FULLPATH(filename) (XENITY_DATADIR "/" filename)

GtkBuilder *xenity_util_load_ui_file (
	const gchar *widget_root, ...) G_GNUC_NULL_TERMINATED;
gchar *xenity_util_strip_newline (gchar *string);
gboolean xenity_util_fill_file_buffer (
	GtkTextBuffer *buffer, const gchar *filename);
const gchar *xenity_util_icon_name_from_filename (const gchar *filename);
void xenity_util_set_window_icon (
	GtkWidget *widget, const gchar *filename, const gchar *default_file);
void xenity_util_set_window_icon_from_icon_name (
	GtkWidget *widget, const gchar *filename, const gchar *default_icon_name);
void xenity_util_set_window_icon_from_file (
	GtkWidget *widget, const gchar *filename);
void xenity_util_show_help (GError **error);
gint xenity_util_return_exit_code (XenityExitCode value);
void xenity_util_exit_code_with_data (XenityExitCode value, XenityData *data);
void xenity_util_show_dialog (GtkWidget *widget, guintptr parent);

gboolean xenity_util_timeout_handle (gpointer data);

G_END_DECLS

#endif /* UTIL_H */
