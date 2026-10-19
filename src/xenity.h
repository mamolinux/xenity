#ifndef XENITY_H
#define XENITY_H

#include <gtk/gtk.h>

G_BEGIN_DECLS

#include <libintl.h>
#define _(String) dgettext (GETTEXT_PACKAGE, String)
#ifdef gettext_noop
#define N_(String) gettext_noop (String)
#else
#define N_(String) (String)
#endif

typedef struct {
	gchar *dialog_title;
	gchar *window_icon;
	gchar *ok_label;
	gchar *cancel_label;
	gchar **extra_label;
	gint width;
	gint height;
	gint exit_code;
	gint timeout_delay;
	gboolean modal;
	guintptr attach;
} XenityData;

typedef enum {
	XENITY_OK,
	XENITY_CANCEL,
	XENITY_ESC,
	XENITY_ERROR,
	XENITY_EXTRA,
	/* Previously, this was not specified to any value, which could cause it to
	 * clash with the custom response ID that happened to match it. We could set
	 * this to a negative value tha doesn't clash with one of GtkDialog's
	 * predefined response ID's as it's doubtful GTK will ever extend the GtkDialog
	 * API at this stage -- but technically negative values are reserved for the
	 * library and positive values for applications, according to gtkdialog.c
	 */
	XENITY_TIMEOUT = INT_MAX
} XenityExitCode;

typedef struct {
	gchar *dialog_text;
	gint day;
	gint month;
	gint year;
	gchar *date_format;
} XenityCalendarData;

typedef enum {
	XENITY_MSG_WARNING,
	XENITY_MSG_QUESTION,
	XENITY_MSG_SWITCH,
	XENITY_MSG_ERROR,
	XENITY_MSG_INFO
} MsgMode;

typedef struct {
	gchar *dialog_text;
	gchar *dialog_icon;
	MsgMode mode;
	gboolean no_wrap;
	gboolean no_markup;
	gboolean default_cancel;
	gboolean ellipsize;
} XenityMsgData;

typedef struct {
	gchar *dialog_text;
	gint value;
	gint min_value;
	gint max_value;
	gint step;
	gboolean print_partial;
	gboolean hide_value;
} XenityScaleData;

typedef struct {
	gchar *uri;
	gboolean multi;
	gboolean directory;
	gboolean save;
	gboolean confirm_overwrite;
	gchar *separator;
	gchar **filter;
} XenityFileData;

typedef struct {
	gchar *dialog_text;
	gchar *entry_text;
	gboolean hide_text;
	const gchar **data;
} XenityEntryData;

typedef struct {
	gchar *dialog_text;
	gchar *entry_text;
	gboolean pulsate;
	gboolean autoclose;
	gboolean autokill;
	gdouble percentage;
	gboolean no_cancel;
	gboolean time_remaining;
} XenityProgressData;

typedef struct {
	gchar *uri;
	gboolean editable;
	gboolean no_wrap;
	gboolean auto_scroll;
	gchar *font;
	GtkTextBuffer *buffer;
	gchar *checkbox;
#ifdef HAVE_WEBKITGTK
	gboolean html;
	gboolean no_interaction;
	gchar *url;
#endif
} XenityTextData;

typedef struct {
	gchar *dialog_text;
	GSList *columns;
	gboolean checkbox;
	gboolean radiobox;
	gboolean hide_header;
	gboolean imagebox;
	gchar *separator;
	gboolean multi;
	gboolean editable;
	gboolean mid_search;
	gchar *print_column;
	gchar *hide_column;
	const gchar **data;
} XenityTreeData;

#ifdef HAVE_LIBNOTIFY
typedef struct {
	gchar *notification_text;
	gboolean listen;
	gchar **notification_hints;
} XenityNotificationData;
#endif

typedef struct {
	gchar *color;
	gboolean show_palette;
} XenityColorData;

typedef struct {
	GSList *list;
	GSList *list_widgets;
	GSList *list_values;
	GSList *column_values;
	GSList *combo_values;
	gchar *dialog_text;
	gchar *separator;
	gchar *date_format;
	//  gchar *hide_column;
	gboolean show_header;
} XenityFormsData;

typedef enum {
	XENITY_FORMS_ENTRY,
	XENITY_FORMS_PASSWORD,
	XENITY_FORMS_CALENDAR,
	XENITY_FORMS_LIST,
	XENITY_FORMS_COMBO
} XenityFormsType;

typedef struct {
	gchar *option_value;
	XenityFormsType type;
	GtkWidget *forms_widget;
} XenityFormsValue;

typedef struct {
	gboolean username;
	gchar *password;
	GtkWidget *entry_username;
	GtkWidget *entry_password;
} XenityPasswordData;

void xenity_calendar (XenityData *data, XenityCalendarData *calendar_data);
void xenity_msg (XenityData *data, XenityMsgData *msg_data);
void xenity_fileselection (XenityData *data, XenityFileData *file_data);
void xenity_entry (XenityData *data, XenityEntryData *entry_data);
void xenity_progress (XenityData *data, XenityProgressData *progress_data);
void xenity_text (XenityData *data, XenityTextData *text_data);
void xenity_tree (XenityData *data, XenityTreeData *tree_data);
#ifdef HAVE_LIBNOTIFY
void xenity_notification (
	XenityData *data, XenityNotificationData *notification_data);
#endif

void xenity_colorselection (
	XenityData *data, XenityColorData *notification_data);
void xenity_scale (XenityData *data, XenityScaleData *scale_data);
void xenity_about (XenityData *data);

void xenity_password_dialog (
	XenityData *data, XenityPasswordData *password_data);
void xenity_forms_dialog (XenityData *data, XenityFormsData *forms_data);
G_END_DECLS

#endif /* XENITY_H */
