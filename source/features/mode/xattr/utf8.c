/// @file features/mode/xattr/utf8.c

#include <stdio.h>

#include "_xattr.h"
#include "debugging.h"
#include "strbuilder.h"
#include "model/types.h"
#include "options/options.h"
#include "graphics/graphics.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define DO_OCT_ESC(chr_) (	00 <= (chr_) && (chr_) <=	07 )
#define DO_HEX_ESC(chr_) ( 0x8 <= (chr_) && (chr_) <= 0x1F )

/* ——————————————————————————————————————————————————————————————— */

#define ADD_ESC_CHR(colour, seq) do {		\
	sb_addcol(sb, (XAT_STR_COL_##colour));	\
	*width += sb_addlit(sb, (seq));			\
} while (0)

#define ADD_ESC_SEQ(colour, fmt) do {		\
	sb_addcol(sb, (XAT_STR_COL_##colour));	\
	*width += sb_printf(sb, (fmt), *chr);	\
} while (0)

/* ——————————————————————————————————————————————————————————————— */

StringBuilder parse_utf8_escaped(size_t *const width, const char *const data, const size_t len) {

	StringBuilder sb = sb_init(len);
	*width = 0;

	/* ——————————————————————————————————————————————————————————————— */

	setActive(RESET_ALL);

	if (XAT_SHOW_LEN()) {
		*width = STRLEN("[len =") + STRLEN("] ");

		sb_addcol(sb, LIGHT_PUNCT);	sb_addchr(sb, '['	);
		sb_addcol(sb, RESET_ALL	 ); sb_addlit(sb, "len ");
		sb_addcol(sb, EQUALS_COL ); sb_addchr(sb, '='	);
		sb_addcol(sb, NUMBER_COL ); *width += sb_printf(sb, " %'zu", len);
		sb_addcol(sb, LIGHT_PUNCT);	sb_addlit(sb, "] "	);
	}

	/* ——————————————————————————————————————————————————————————————— */

	sb_addcol(sb, XAT_STR_COL_QUO);
	*width += sb_addchr(sb, '"');

	const size_t prefix_len = sb_length(sb);
	/*TEMP*/ (void)prefix_len;

	/* ——————————————————————————————————————————————————————————————— */

	for (const char *chr = data; chr < data + len; chr++) {
		switch (*chr) {
			case '\\': ADD_ESC_CHR(GEN, "\\\\"); break; // ›BD0060
			case '\0': ADD_ESC_CHR(NUL, "\\0" ); break; // \e[007m
			case '\a': ADD_ESC_CHR(BEL, "\\a" ); break; // \e[032m
			case '\b': ADD_ESC_CHR(GEN, "\\b" ); break; // ›BD0060
			case '\v': ADD_ESC_CHR(GEN, "\\v" ); break; // ›BD0060
			case '\f': ADD_ESC_CHR(GEN, "\\f" ); break; // ›BD0060
			case '\n': ADD_ESC_CHR(NLS, "\\n" ); break; // \e[033m
			case '\r': ADD_ESC_CHR(NLS, "\\r" ); break; // \e[033m
			case '\t': ADD_ESC_CHR(SPC, "\\t" ); break; // \e[034m
			case ' ' : ADD_ESC_CHR(SPC, "·"	  ); break; // \e[034m
			case  033: ADD_ESC_CHR(ESC, "\\e" ); break; // \e[094m
			case 0x7F: ADD_ESC_CHR(DEL, "^?"  ); break; // \e[035m

			default: {
				if		(DO_OCT_ESC(*chr)) ADD_ESC_SEQ(OCT, "\\%hhu" ); // \e[091m
				else if (DO_HEX_ESC(*chr)) ADD_ESC_SEQ(HEX, "\\x%02X"); // \e[095m
				else {
					sb_addcol(sb, XAT_STR_COL_REG); // \e[092m
					sb_addchr(sb, *chr);
					(*width)++;
				}
			}
		}

		/*FIXME*/
		if (*chr == ' ') *width -= (STRLEN("·") - 1);
	}

	/* ——————————————————————————————————————————————————————————————— */

	sb_addcol(sb, XAT_STR_COL_QUO);
	sb_addchr(sb, '"');
	(*width)++;

	/*TODO*/ if (false) *width = VAL_CONTAINS_NL;

	/* ——————————————————————————————————————————————————————————————— */

	return sb;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
