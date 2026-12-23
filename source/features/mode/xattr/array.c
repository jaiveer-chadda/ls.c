/// @file features/mode/xattr/array.c

#include "_xattr.h"
#include "strbuilder.h"
#include "options/options.h"
#include "graphics/graphics.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

const char *parse_byte_array(const char *const data, const size_t len) {

	StringBuilder sb = sb_init(len * 3);

	/* ——————————————————————————————————————————————————————————————— */

	sb_addchr(sb, '[');

	for (size_t i = 0; i < len; i++) {
		if (i != 0) sb_addlit(sb, ", ");

		if (i < BYTE_ARRAY_MAXLEN) {
			sb_printf(sb, "%02hhX", data[i]);
		} else {
			sb_addlit(sb, "...");
			break;
		}
	}

	sb_printf(sb, "] [len = %'zu]", len);

	/* ——————————————————————————————————————————————————————————————— */

	return sb_strdup(sb);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
