/// @file features/mode/xattr/macl.c

#include <stdio.h>

#include "malloc.h"
#include "debugging.h"
#include "strbuilder.h"

#include "_xattr.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/// Whether a given index is an index at which a UUID has a separator.
#define IS_UUID_SEP(idx) \
	((idx) == 4 || (idx) == 6 || (idx) == 8 || (idx) == 10)

/* ——————————————————————————————————————————————————————————————— */

#define FLAG_SEP_STR	";"
#define UUID_SEP_CHR	'-'

#define FLAG_STR_LEN	(STRLEN("00C1") + STRLEN(FLAG_SEP_STR))
#define UUID_STR_LEN	(STRLEN("4E036806-9DE8-4926-ABA1-8B677D68F684"))
#define MACL_STR_LEN	(FLAG_STR_LEN + UUID_STR_LEN)

#define MACL_BEG_STR	"<["
#define MACL_END_STR	"]>"
#define MACL_SEP_STR	",\n  " // this string's trailing spaces should be equal to `len(MACL_BEG_STR)`

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

const char *parse_macl(const char *const data, const size_t len) {
	assert(len % MACL_DATA_LEN == 0);
	const size_t chunk_count = len / MACL_DATA_LEN;

	// initially allocate enough memory for at least one entry
	StringBuilder sb = sb_init(STRLEN(MACL_BEG_STR) + MACL_STR_LEN + STRLEN(MACL_END_STR));
	bool is_first = true;

	/* ——————————————————————————————————————————————————————————————— */

	sb_addlit(sb, MACL_BEG_STR);

	for (size_t chunk = 0; chunk < chunk_count; chunk++) {
		const uint8_t *const chk_data = (const uint8_t*)(&data[chunk * MACL_DATA_LEN]);

		// ignore chunks whose flags == 0
		if (chk_data[0] == 0x00 && chk_data[1] == 0x00) continue;

		/* ——————————————————————————————————————————————————————————————— */

		// add the separator string before every entry except the first
		if (!is_first) sb_addlit(sb, MACL_SEP_STR);
		is_first = false;

		// add the two flag bytes, preserving their original order
		sb_printf(sb, "%02hhX%02hhX%s", chk_data[0], chk_data[1], FLAG_SEP_STR);

		/* ——————————————————————————————————————————————————————————————— */

		// format the 16 UUID bytes in standard UUID notation
		for (size_t i = 0; i < UUID_DATA_LEN; i++) {
			if (IS_UUID_SEP(i)) sb_addchr(sb, UUID_SEP_CHR);
			sb_printf(sb, "%02hhX", chk_data[i + 2]);
		}
	}

	sb_addlit(sb, MACL_END_STR);

	/* ——————————————————————————————————————————————————————————————— */

	return sb_strdup(sb);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
