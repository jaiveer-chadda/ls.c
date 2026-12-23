/// @file features/mode/xattr/utf8.c

#include <stdio.h>

#include "_xattr.h"
#include "debugging.h"
#include "strbuilder.h"
#include "model/types.h"
#include "options/options.h"
#include "graphics/graphics.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline void add_esc_seq(StringBuilder sb, const Colour colour, const char *restrict fmt, const char chr) {
	char esc_buf[5] = {0};
	const int esc_len = snprintf(esc_buf, sizeof(esc_buf), fmt, chr);

	sb_addcol(sb, colour);
	sb_addstr(sb, esc_buf, esc_len);
}

/* ——————————————————————————————————————————————————————————————— */

const char *parse_utf8_escaped(const char *const data, const size_t len) {

	StringBuilder sb = sb_init(len);

	if (XAT_STR_LEN()) {
		char length_buf[64] = {0};

		const int length_str_len = snprintf(length_buf, sizeof(length_buf),
			"%s[%slen %s= %s%'zu%s] ",

			getcol(PUNCT), /*[*/ RESET_IFCOL, /*len*/
			ANSI_IFCOL("96"), /*=*/
			ANSI_IFCOL("38;5;216"), len,
			PUNCT_ANSI /*]*/
		);

		if (length_str_len > 0) {
			sb_addstr(sb, length_buf, length_str_len);
		} else {
			debug(ERROR, "`snprintf` error - likely length string too long");
		}
	}

	sb_addcol(sb, XAT_STR_COL_QUO);
	sb_addchr(sb, '"');

	for (const char *chr = data; chr < data + len; chr++) {
		switch (*chr) {
			case '\\': sb_addcol(sb, XAT_STR_COL_GEN); sb_addlit(sb, "\\\\"	); break; // ›BD0060
			case '\0': sb_addcol(sb, XAT_STR_COL_NUL); sb_addlit(sb, "\\0"	); break; // \e[007m
			case '\a': sb_addcol(sb, XAT_STR_COL_BEL); sb_addlit(sb, "\\a"	); break; // \e[032m
			case '\b': sb_addcol(sb, XAT_STR_COL_GEN); sb_addlit(sb, "\\b"	); break; // ›BD0060
			case '\v': sb_addcol(sb, XAT_STR_COL_GEN); sb_addlit(sb, "\\v"	); break; // ›BD0060
			case '\f': sb_addcol(sb, XAT_STR_COL_GEN); sb_addlit(sb, "\\f"	); break; // ›BD0060
			case '\n': sb_addcol(sb, XAT_STR_COL_NLS); sb_addlit(sb, "\\n"	); break; // \e[033m
			case '\r': sb_addcol(sb, XAT_STR_COL_NLS); sb_addlit(sb, "\\r"	); break; // \e[033m
			case '\t': sb_addcol(sb, XAT_STR_COL_SPC); sb_addlit(sb, "\\t"	); break; // \e[034m
			case ' ' : sb_addcol(sb, XAT_STR_COL_SPC); sb_addlit(sb, "·"	); break; // \e[034m
			case  033: sb_addcol(sb, XAT_STR_COL_ESC); sb_addlit(sb, "\\e"	); break; // \e[094m
			case 0x7F: sb_addcol(sb, XAT_STR_COL_DEL); sb_addlit(sb, "^?"	); break; // \e[035m

			default: {
				if		( 00 <= *chr && *chr <=   07) add_esc_seq(sb, XAT_STR_COL_OCT, "\\%hhu" , *chr); // \e[091m
				else if (0x8 <= *chr && *chr <= 0x1F) add_esc_seq(sb, XAT_STR_COL_HEX, "\\x%02X", *chr); // \e[095m
				else {
					sb_addcol(sb, XAT_STR_COL_REG); // \e[092m
					sb_addchr(sb, *chr);
				}
			}
		}
	}

	sb_addcol(sb, XAT_STR_COL_QUO);
	sb_addchr(sb, '"');

	return sb_strdup(sb);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
