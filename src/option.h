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
 * License along with this library; if not, see <http://www.gnu.org/licenses/>.
 *
 * Authors: Glynn Foster <glynn.foster@sun.com>
 *          Lucas Rocha <lucasr@im.ufba.br>
 */

#ifndef OPTION_H
#define OPTION_H

#include "xenity.h"
#include <glib.h>
#include <langinfo.h>
#ifdef HAVE_LOCALE_H
#include <locale.h>
#endif

typedef enum {
	MODE_CALENDAR,
	MODE_ENTRY,
	MODE_ERROR,
	MODE_FILE,
	MODE_LIST,
	MODE_PROGRESS,
	MODE_QUESTION,
	MODE_TEXTINFO,
	MODE_WARNING,
	MODE_SCALE,
	MODE_INFO,
#ifdef HAVE_LIBNOTIFY
	MODE_NOTIFICATION,
#endif
	MODE_COLOR,
	MODE_PASSWORD,
	MODE_FORMS,
	MODE_ABOUT,
	MODE_VERSION,
	MODE_LAST
} XenityDialogMode;

typedef enum {
	ERROR_SYNTAX,
	ERROR_SUPPORT,
	ERROR_DIALOG,
	ERROR_LAST
} XenityError;

typedef struct {
	XenityDialogMode mode;
	XenityData *data;

	XenityCalendarData *calendar_data;
	XenityMsgData *msg_data;
	XenityScaleData *scale_data;
	XenityFileData *file_data;
	XenityEntryData *entry_data;
	XenityProgressData *progress_data;
	XenityTextData *text_data;
	XenityTreeData *tree_data;
#ifdef HAVE_LIBNOTIFY
	XenityNotificationData *notification_data;
#endif
	XenityColorData *color_data;
	XenityPasswordData *password_data;
	XenityFormsData *forms_data;
} XenityParsingOptions;

void xenity_option_error (gchar *string, XenityError error);

XenityParsingOptions *xenity_option_parse (gint argc, gchar **argv);

void xenity_option_free (void);

#endif /* OPTION_H */
