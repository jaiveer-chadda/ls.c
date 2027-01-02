/// @file features/mode/xattr/array.c

#include "_xattr.h"
#include "strbuilder.h"
#include "options/options.h"
#include "graphics/graphics.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

StringBuilder parse_byte_array(size_t *const width, const char *const data, const size_t len) {

	StringBuilder sb = sb_init(len * 3);
	*width = 0;

	/* ——————————————————————————————————————————————————————————————— */

	setActive(RESET_ALL);

	if (XAT_SHOW_LEN()) {
		*width = STRLEN("[len =") + STRLEN("] [ ");

		sb_addcol(sb, LIGHT_PUNCT);	sb_addchr(sb, '['	);
		sb_addcol(sb, RESET_ALL	 ); sb_addlit(sb, "len ");
		sb_addcol(sb, EQUALS_COL ); sb_addchr(sb, '='	);
		sb_addcol(sb, NUMBER_COL ); *width += sb_printf(sb, " %'zu", len);
		sb_addcol(sb, LIGHT_PUNCT);	sb_addlit(sb, "] [ ");
	}

	for (size_t i = 0; i < len; i++) {
		if (i != 0) {
			sb_addcol(sb, LIGHT_PUNCT);
			sb_addlit(sb, ", ");
			*width += STRLEN(", ");
		}

		if (i < BYTE_ARRAY_MAXLEN) {
			sb_addcol(sb, NUMBER_COL ); sb_printf(sb, "%02hhX", data[i]);
			*width += STRLEN("HH");
		} else {
			sb_addcol(sb, LIGHT_PUNCT); sb_addlit(sb, "...");
			*width += STRLEN("...");
			break;
		}
	}

	sb_addcol(sb, LIGHT_PUNCT); sb_addlit(sb, " ]");
	sb_addcol(sb, RESET_ALL	 );
	*width += STRLEN(" ]");

	/* ——————————————————————————————————————————————————————————————— */

	return sb;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
