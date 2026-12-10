/// @file icons/icons.c

#include <stdio.h>
#include <string.h>

#include "icons.h"
#include "strings.h"
#include "debugging.h"
#include "definitions.h"
#include "config/iconfig.h"

#include "options/options.h"
#include "features/features.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define DEFAULT_ICON_ARR(type) ( \
	(type) == ICTYPE_FILENAME ? FILENAME_ICONS : \
	(type) == ICTYPE_FILE_EXT ? FILE_EXT_ICONS : \
	(type) == ICTYPE_DIRNAME  ? DIRNAME_ICONS  : \
	(type) == ICTYPE_DIR_EXT  ? DIR_EXT_ICONS  : \
	(void*)(assert(false, "unknown icon type"))	 \
)

#define REACHED_END_OF_ICONS(icn) ( \
	((icn.pattern) == NO_PATTERN) && \
	((icn.icon)	== NO_ICON))

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline icon_t getGenericIcon(const FileStat *const pFS, const bool is_dir, const bool has_ext) {

	const TargetInfo *target = pFS->f ? pFS->f->target : NULL;

	if (target != NULL) {
		while (target != NULL) {
			if (target->loop_to != -1) return IC_ELOOP; // 
			if (target->target == NULL) break;

			target = target->target;
		}

		if (target->suffix == DIR_SUFFIX) return IC_SYMLINK_DIR; // 󱧮
		return IC_SYMLINK; // 󱪓
	}

	if (is_dir) {
		if (pFS->f != NULL && pFS->f->mount != NULL) return IC_MOUNT_POINT; // 
		if (pFS->err_no != 0) return IC_DIR_ERROR; // 󱧸

		return DEFAULT_DIR_ICON; // 󰉋
	}

	switch (pFS->mode & TYPE_MASK) {
		case S_IFIFO: return IC_FIFO	; // 󰢪
		case S_IFCHR: return IC_CHRDEV	; // 󰥛
		case S_IFBLK: return IC_BLKDEV	; // 
		case S_IFSOC: return IC_SOCKET	; // 󱇰
		case S_IFWHT: return IC_WHITEOUT; // 󰟢
	}

	return has_ext ? UNKNOWN_EXT_ICON : DEFAULT_FILE_ICON; // 󰡯 / 
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline icon_t findIconMatch(const char *const check_str, const IconType ic_type) {

	assert(ic_type < ICTYPE_COUNT, "unknown icon type");

	const Icon *const dflt_arr = DEFAULT_ICON_ARR(ic_type);
	const Icon *const icon_arr = ICON_DEFINITIONS[ic_type];
	const size_t	  ic_count = ICON_DEFS_COUNTS[ic_type];

	size_t i;
	Icon icon;

	// first check all icons defined in the config file
	if (icon_arr != NULL) {
		for (icon = icon_arr[( i = 0 )]; i <= ic_count; icon = icon_arr[i++] ) {
			if (strcmp(icon.pattern, check_str) == 0) return icon.icon;
		}
	}

	// if none of the custom-defined icons matched, then fall back to the default icon definitions
	if (dflt_arr != NULL) {
		for (icon = dflt_arr[( i = 0 )]; !REACHED_END_OF_ICONS(icon); icon = dflt_arr[i++] ) {
			if (strcmp(icon.pattern, check_str) == 0) return icon.icon;
		}
	}

	return NO_ICON; // if nothing matched, return `L'\0'` - the file will fall back to using its type's default icon
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

icon_t getIcon(const FileStat *const pFS) {

	initIconConfig();

	/* ——————————————————————————————————————————————————————————————— */

	// determine which name we'll be using to find the icon
	// note: we use the `abspath`, so that, e.g. if we're in the dir `/path/to/source`,
	//  the function will match `source`, instead of trying to match `.`
	const char *const filename = pFS->abspath != NULL ? pFS->abspath : pFS->name;
	const bool is_dir = isFSDir(pFS);

	// `toLower` makes `filename` lowercase, pasting the result into `name_buf`
	path_t name_buf = {0};
	toLower(name_buf, filename);

	// find the basename of the file, since that's the only part that needs to be matched
	const char *const basename = getBasename(name_buf);

	// if there's no `/` in the name, then just revert to the normal name
	//	if there _is_ a `/`, then move the pointer over by one, so the `/` isn't included
	const char *const name = (basename == NULL) ? name_buf : basename + 1;

	/* ——————————————————————————————————————————————————————————————— */

	// which array we should search in when looking for icons
	const IconType name_type = (is_dir ? ICTYPE_DIRNAME : ICTYPE_FILENAME);
	// see if the filename matches any of the names in `ICON_DEFINITIONS[name_type]`
	icon_t icon = findIconMatch(name, name_type);
	// if it matches, then it was a success - return that icon
	if (icon != NO_ICON) return icon;

	/* ——————————————————————————————————————————————————————————————— */

	// if it didn't match any exact names, then check if it has an extension by finding the last full stop
	const char *const extension = strrchr(name + 1, '.'); // the +1 stops it from trying to match dotfiles
	// if it doesn't have an extension, return one of the default icons
	if (extension == NULL) return getGenericIcon(pFS, is_dir, false); //  / 

	// once again, find the appropriate icon array for dirs/files
	const IconType ext_type = (is_dir ? ICTYPE_DIR_EXT : ICTYPE_FILE_EXT);

	// if it _does_ have an extension, check that extension for matches
	icon = findIconMatch(extension + 1, ext_type); // note: +1 so we don't include the literal '.'
	if (icon != NO_ICON) return icon;

	// if no match was found, and the file isn't a directory, return the 'unknown' icon.
	//	this way, the unknown file icon 󰡯 will only be used in the case of an _unknown_ extension,
	// 	rather than, as eza does it, for _all_ files without extensions
	return getGenericIcon(pFS, is_dir, true); //  / 󰡯
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void print_icon(const FileStat *const pFS) {
	if (!do_icon()) return;

	Colour colour = {0};

	if (DO_COLOUR()) {
		colour = file_colour_esc[pFS->file_col];

		// if the colour has a background, then set its forground to the background colour
		if (has_bg(colour)) {
			colour.fg = colour.bg;
			colour.bg = G_NO_BG;
		}

		if (doDimFile(pFS)) colour.style |= G_DIM;

		// the icon also shouldn't have any underlining
		if (colour.style & G_UNDER ) colour.style &= ~G_UNDER ;
		if (colour.style & G_DUNDER) colour.style &= ~G_DUNDER;
	}

	printf("%s" "%s" "%lc",
		PRE_ICON_PAD,
		getcol(colour),
		(pFS->icon == NO_ICON) ? IC_ERROR : pFS->icon
	);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
