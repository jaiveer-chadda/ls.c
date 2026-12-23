/// @file features/mode/xattr/array.c

#include <stdio.h>

#include "_xattr.h"
#include "strbuilder.h"
#include "options/options.h"
#include "graphics/graphics.h"

/* ——————————————————————————————————————————————————————————————— */

#define SIZE_MAX_STRLEN	STRLEN("18,446,744,073,709,551,615")
#define SIZE_SUFFIX_LEN	STRLEN("] [len = ") + SIZE_MAX_STRLEN + STRLEN("]")

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

const char *parse_byte_array(const char *const data, const size_t len) {

	StringBuilder sb = sb_init(len * 3);

	/* ——————————————————————————————————————————————————————————————— */

	sb_addchr(sb, '[');

	char chr_buf[3] = {0};

	for (size_t i = 0; i < len; i++) {
		if (i != 0) sb_addlit(sb, ", ");

		if (i < BYTE_ARRAY_MAXLEN) {
			snprintf(chr_buf, sizeof(chr_buf), "%02hhX", data[i]);
			sb_addstr(sb, chr_buf, sizeof(chr_buf) - 1);
		} else {
			sb_addlit(sb, "...");
			break;
		}
	}

	/* ——————————————————————————————————————————————————————————————— */

	char len_buf[SIZE_SUFFIX_LEN + 1] = {0};
	const int len_buf_size = snprintf(len_buf, sizeof(len_buf), "] [len = %'zu]", len);

	sb_addstr(sb, len_buf, len_buf_size);

	/* ——————————————————————————————————————————————————————————————— */

	return sb_strdup(sb);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
