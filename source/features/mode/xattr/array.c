/// @file features/mode/xattr/array.c

#include "_xattr.h"
#include "strbuilder.h"
#include "options/options.h"
#include "graphics/graphics.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

const char *parse_byte_array(const char *const data, const size_t len) {

	StringBuilder sb = sb_init(len * 3);

	/* ——————————————————————————————————————————————————————————————— */

	setActive(RESET_ALL);

	sb_addcol(sb, LIGHT_PUNCT);	sb_addchr(sb, '['	);
	sb_addcol(sb, RESET_ALL	 ); sb_addlit(sb, "len ");
	sb_addcol(sb, EQUALS_COL ); sb_addchr(sb, '='	);
	sb_addcol(sb, NUMBER_COL ); sb_printf(sb, " %'zu%s] [ ", len, getcol(LIGHT_PUNCT));

	for (size_t i = 0; i < len; i++) {
		if (i != 0) { sb_addcol(sb, LIGHT_PUNCT); sb_addlit(sb, ", "); }

		if (i < BYTE_ARRAY_MAXLEN) {
			sb_addcol(sb, NUMBER_COL ); sb_printf(sb, "%02hhX", data[i]);
		} else {
			sb_addcol(sb, LIGHT_PUNCT); sb_addlit(sb, "...");
			break;
		}
	}

	sb_addcol(sb, LIGHT_PUNCT); sb_addlit(sb, " ]");
	sb_addcol(sb, RESET_ALL	 );

	/* ——————————————————————————————————————————————————————————————— */

	return sb_strdup(sb);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
