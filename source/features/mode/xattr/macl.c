/// @file features/mode/xattr/macl.c

#include <stdio.h>

#include "malloc.h"
#include "debugging.h"
#include "strbuilder.h"
#include "options/options.h"

#include "_xattr.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/// Whether a given index is an index at which a UUID has a separator.
#define IS_UUID_SEP(idx) \
	((idx) == 4 || (idx) == 6 || (idx) == 8 || (idx) == 10)

/* ——————————————————————————————————————————————————————————————— */

#define MACL_BEG_STR	"<["
#define MACL_END_STR	"]>"

#define FLAG_STR_LEN	(STRLEN("F1F2") + STRLEN(FLAG_SEP_STR))
#define UUID_STR_LEN	(STRLEN("UUIDUUID-UUID-UUID-UUID-UUIDUUIDUUID"))
#define MACL_STR_LEN	(FLAG_STR_LEN + UUID_STR_LEN)

//						 STRLEN("<[F1F2;UUIDUUID-UUID-UUID-UUID-UUIDUUIDUUID]>")
#define MACL_LINELEN	(STRLEN(MACL_BEG_STR) + FLAG_STR_LEN + UUID_STR_LEN + STRLEN(MACL_END_STR))

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

StringBuilder parse_macl(size_t *const width, const char *const data, const size_t len) {
	assert(len % MACL_DATA_LEN == 0);
	const size_t chunk_count = len / MACL_DATA_LEN;

	assert(chunk_count != 0);

	/* ——————————————————————————————————————————————————————————————— */

	// initially allocate enough memory for at least one entry
	StringBuilder sb = sb_init(STRLEN(MACL_BEG_STR) + MACL_STR_LEN + STRLEN(MACL_END_STR));
	bool is_first = true;
	size_t parsed_chunks = 0;

	/* ——————————————————————————————————————————————————————————————— */

	setActive(RESET_ALL);

	sb_addcol(sb, PAREN_COL	 ); sb_addchr(sb, '<');
	sb_addcol(sb, LIGHT_PUNCT); sb_addchr(sb, '[');

	for (size_t chunk = 0; chunk < chunk_count; chunk++) {
		const uint8_t *const chk_data = (const uint8_t*)(&data[chunk * MACL_DATA_LEN]);

		// ignore chunks whose flags == 0
		if (chk_data[0] == 0x00 && chk_data[1] == 0x00) continue;

		/* ——————————————————————————————————————————————————————————————— */

		// add the separator string before every entry, except the first
		if (!is_first) {
			sb_addcol(sb, LIGHT_PUNCT);
			sb_addlit(sb, MACL_SEP_STR);
			// add the same number of spaces as the beginning string is long,
			//	so that all the indentation lines up
			sb_memset(sb, ' ', STRLEN(MACL_BEG_STR));
		}
		is_first = false;

		// add the two flag bytes, preserving their original order, then add the separating string
		sb_addcol(sb, FLAG_COL	 ); sb_printf(sb, "%02hhX%02hhX", chk_data[0], chk_data[1]);
		sb_addcol(sb, LIGHT_PUNCT); sb_addlit(sb, FLAG_SEP_STR);

		/* ——————————————————————————————————————————————————————————————— */

		sb_addcol(sb, UUID_COL);

		// format the 16 UUID bytes in standard UUID notation
		for (size_t i = 0; i < UUID_DATA_LEN; i++) {
			if (IS_UUID_SEP(i)) sb_addchr(sb, UUID_SEP_CHR);
			sb_printf(sb, "%02hhX", chk_data[i + 2]);
		}

		parsed_chunks++;
	}

	sb_addcol(sb, LIGHT_PUNCT); sb_addchr(sb, ']');
	sb_addcol(sb, PAREN_COL	 ); sb_addchr(sb, '>');

	/* ——————————————————————————————————————————————————————————————— */

	*width = parsed_chunks <= 1 ? MACL_LINELEN : (size_t)-1;
	return sb;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
