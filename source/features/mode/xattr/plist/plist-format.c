/// @file features/mode/xattr/plist/plist-format.c

#include <stdio.h>
#include <string.h>

#include "malloc.h"
#include "strings.h"
#include "debugging.h"
#include "strbuilder.h"
#include "options/options.h"

#include "_plist_format.h"

/* ——————————————————————————————————————————————————————————————— */

/*TODO*/ // dynamically determine
/*TODO*/ #define DATA_PRINT_LINE_LEN 120

/* ——————————————————————————————————————————————————————————————— */

/* ── ── get_tag_type() ── ───────────────────────────────────────────────────────────────────────────────────────── */

static inline PLTagType get_tag_type(size_t *const p_tag_len, const char *const tag_begin) {
	#define X(type, ...) \
		if (memcmp(tag_begin, (#type), ( *p_tag_len = STRLEN(#type) )) == 0) return (PLT_##type);
	PLIST_TYPE_TABLE
	#undef X

	*p_tag_len = 0;
	return PLT_UNKNOWN;
}

/* ── ── add_newline() ── ────────────────────────────────────────────────────────────────────────────────────────── */

static inline void add_newline(StringBuilder sb, const size_t indent) {

	static bool is_first;

	/* —————————————————————————————————— */

	// this is just a quick & dirty way for the `format_plist` function
	//	to mark that this is the first line printed
	if (sb == NULL && indent == (size_t)-1) {
		is_first = true;
		return;
	}

	/* —————————————————————————————————— */

	assert(sb != NULL);
	assert(PLIST_TABSIZE() >= 0);
	size_t total_indent = indent * PLIST_TABSIZE();

	if (total_indent > UINT8_MAX) total_indent = UINT8_MAX;

	/* —————————————————————————————————— */

	if (!is_first) sb_addchr(sb, '\n');
	is_first = false;

	if (total_indent == 0) return;

	/* —————————————————————————————————— */

	if (!XAT_INDENT_GUIDES()) {
		sb_memset(sb, ' ', total_indent);
		return;
	}

	/* —————————————————————————————————— */

	for (size_t i = 0; i < indent; i++) {
		if (!DO_COLOUR()) sb_addwchr(sb, INDENT_GUIDE_CHAR);
		else sb_printf(sb, ANSI8("%hhu;2") "%C", RAINBOW[i % RAINBOW_LEN], INDENT_GUIDE_CHAR);

		sb_memset(sb, ' ', PLIST_TABSIZE() - 1);
	}

	if (DO_COLOUR()) sb_addlit(sb, RESET);
}

/* ── ── add_tag() ── ────────────────────────────────────────────────────────────────────────────────────────────── */

typedef enum PLTagOptions {
	PRINT_OPEN_TAG = 1, PRINT_CLOSE_TAG	 = 2, PRINT_BOTH_TAGS = (PRINT_OPEN_TAG | PRINT_CLOSE_TAG),
	PRINT_SELF_TAG = 4, PRINT_PLIST_OPEN = 5,
} PLTagOptions;

/* ——————————————————————————————————————————————————————————————— */

static inline void add_tag(StringBuilder sb,
	const PLTagType tag_type, const char *const content, const size_t content_len, const PLTagOptions tag_opts
) {
	assert(PRINT_OPEN_TAG <= tag_opts && tag_opts <= PRINT_PLIST_OPEN,
		"at least one of the options should be selected, and that option should be a valid option"
	);

	/* ——————————————————————————————————————————————————————————————— */

	const PLTagInfo info = PLIST_TAG_INFO[tag_type];

	switch (tag_opts) {

		/* —— self closing <tag/> ———————————————————————————————————————— */

		case PRINT_SELF_TAG: {
			assert(content == NULL && content_len == 0);
			if (!DO_COLOUR()) {
				sb_addchr(sb, '<');
				sb_addstr(sb, info.string, info.length);
				sb_addlit(sb, "/>");

				return;
			}

			sb_printf(sb, ANSI8("%hd;2") "<%s%s%s/>", info.tag_col, ANSI(NODIM), info.string, ANSI(DIM));
			break;
		}

		/* —— opening <plist> tag ———————————————————————————————————————— */

		case PRINT_PLIST_OPEN: {
			if (!DO_COLOUR()) {
				sb_addlit(sb, "<plist version=\"");
				sb_addstr(sb, content, content_len);
				sb_addlit(sb, "\">");

				return;
			}

			sb_printf(sb,
					ANSI8("%hd;2" )	"<"
					"%s"			"plist "
					"%s"			"version"
					ANSI8("%hd"	  )	"="
					ANSI8("%hd;2" )	"\""
					ANSI8("%hd","")	"%.*s"
					ANSI8("%hd;2" )	"\""
					ANSI8("%hd"	  )	">",
				PLIST_TAG_INFO[PLT_plist ].tag_col,	// <
				ANSI(NODIM),						// plist
				RESET,								// version
				EQUALS_SIGN_COL,					// =
				PLIST_TAG_INFO[PLT_string].con_col,	// "
				PLIST_TAG_INFO[PLT_real	 ].con_col,
				(int)content_len, content,			// 1.0
				PLIST_TAG_INFO[PLT_string].con_col,	// "
				PLIST_TAG_INFO[PLT_plist ].tag_col	// >
			);

			break;
		}

		/* —— generic / all other tags ——————————————————————————————————— */

		default: {
			const bool
				do_open	 = tag_opts & PRINT_OPEN_TAG,
				do_close = tag_opts & PRINT_CLOSE_TAG,
				do_cont	 = content != NULL && content_len != 0;

			if (!DO_COLOUR()) {
				if (do_open	) sb_printf(sb, "<%s>" , info.string);
				if (do_cont	) sb_addstr(sb, content, content_len);
				if (do_close) sb_printf(sb, "</%s>", info.string);

				return;
			}

			if (do_open	) sb_printf(sb, ANSI8("%hd;2" )"<%s%s%s>" , info.tag_col, ANSI(NODIM), info.string, ANSI(DIM));
			if (do_cont	) sb_printf(sb, ANSI8("%hd","")"%.*s"	  , info.con_col, (int)content_len, content);
			if (do_close) sb_printf(sb, ANSI8("%hd;2" )"</%s%s%s>", info.tag_col, ANSI(NODIM), info.string, ANSI(DIM));

			break;
		}
	}

	/* —— reset colour & return —————————————————————————————————————— */

	assert(DO_COLOUR(), "by the time we get here, all non-colour paths should have returned");
	// always print a reset sequence after any coloured tag
	sb_addlit(sb, RESET);
}

/* ── ── process_data_tag() ── ───────────────────────────────────────────────────────────────────────────────────── */

static inline size_t process_data_tag(
	StringBuilder main_sb,
	const char *const PLIST_END	, const size_t BUF_REMAINING,
	const char *const LINE_END	, const size_t indent,
	const char *const line_ni	, const size_t line_len_ni
) {
	assert(line_len_ni == STRLEN("<data>"));
	assert(memcmp(line_ni, "<data>", line_len_ni) == 0);

	/* —— find tag boundaries ———————————————————————————————————————— */

	// the `<data>` tag's contents begin at `LINE_END`,
	//	and we have `BUF_REMAINING` bytes from the end of `<data>` to the end of the (entire) buffer
	const char *const data_cls_tag = memmem(LINE_END, BUF_REMAINING, "</data>", STRLEN("</data>"));
	assert(data_cls_tag != NULL);

	// the _tag_'s contents might begin at `LINE_END`,
	//	but the actual 64b data begins at the first non-space/tab/NL character after the `<data>` tag
	const char *const data_begin = LINE_END + strspn(LINE_END, IFS);
	assert(*data_begin != '\0');

	/* —— find content boundaries ———————————————————————————————————— */

	// find the first character before `</data>` that isn't whitespace
	const char *chr = data_cls_tag;
	while (!memchr(IFS, *(chr--), STRLEN(IFS))); // while (*chr not in IFS)
	const char *const data_end = chr - 1;

	assert(data_begin < data_end, "if this isn't true, `data_len` will end up being negative");

	const size_t data_len = data_end - data_begin;
	assert(data_len != 0);

	/* —— collect contents into buffer ——————————————————————————————— */

	const char *data_line_beg = data_begin;
	const char *data_line_end = NULL;
	size_t		data_line_len = 0;

	StringBuilder data_sb = sb_init(data_len);

	while (data_line_end < data_end) {
		const size_t buf_remaining = PLIST_END - data_line_beg;

		data_line_end = memchr(data_line_beg, '\n', buf_remaining);
		data_line_len = data_line_end - data_line_beg;

		sb_addstr(data_sb, data_line_beg, data_line_len);

		data_line_beg = data_line_end + STRLEN("\n") + indent;
	}

	/* —— parse & format data ———————————————————————————————————————— */

	const size_t raw_data_len  = sb_length(data_sb);
	const char *const raw_data = sb_strptr(data_sb);
	const char *const raw_data_end = raw_data + raw_data_len;

	const size_t lines_to_print = raw_data_len / DATA_PRINT_LINE_LEN;

	for (size_t lines_printed = 0; lines_printed <= lines_to_print; lines_printed++) {
		const char *const line_begin = raw_data + (lines_printed * DATA_PRINT_LINE_LEN);

		const size_t bytes_left = raw_data_end - line_begin;
		const bool is_last_line = bytes_left < DATA_PRINT_LINE_LEN;

		const size_t bytes_to_print = is_last_line ? bytes_left : DATA_PRINT_LINE_LEN;

		add_newline(main_sb, indent + 1);
		sb_printf(main_sb, ANSI8("%hd"), PLIST_TAG_INFO[PLT_data].con_col);
		sb_addstr(main_sb, line_begin, bytes_to_print);
	}

	/* —— cleanup & return ——————————————————————————————————————————— */

	sb_free(data_sb);

	// this number should point to the newline before `\t</data>`
	//	it technically represents the number of bytes parsed, but it's easier to think of it as a pointer
	return data_end - LINE_END;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ── ── process_line() ── ───────────────────────────────────────────────────────────────────────────────────────── */

static inline size_t process_line(
	StringBuilder sb, const char *const line, const size_t line_len, const char *const PLIST_END
) {

	static bool next_is_cont_line = false;
	const  bool this_is_cont_line = next_is_cont_line;

	next_is_cont_line = false;

	/* —— set line constants ————————————————————————————————————————— */

	if (line_len == 0) return 0;

	const char *const LINE_END = line + line_len;
	const size_t BUF_REMAINING = PLIST_END - LINE_END;

	/* —— strip indent from line ————————————————————————————————————— */

	// find the first non-space character in `line`
	const size_t indent = strspn(line, SPACES);
	const size_t line_len_ni  = line_len - indent; // note: "ni" == "no indent"
	const char *const line_ni = line + indent;

	// if the line only contains whitespace, skip it
	if (line_len_ni == 0 || line_ni[0] == '\n') {
		debug(INFO, "empty line in plist");
		return 0;
	}

	if (indent * PLIST_TABSIZE() > UINT8_MAX) debug(WARNING, "xml indent very large - spaces truncated");

	/* —— error - no tag found ——————————————————————————————————————— */

	const bool is_tag = line_ni[0] == '<';
	const bool is_end = line_ni[1] == '/';

	// a line that isn't a tag, and isn't part of a multiline `<data>` or `<string>` construct
	if (!is_tag) {
		debug(WARNING, "\ncompletely unknown line encountered: `%.*s`", (int)line_len, line);
		if (!this_is_cont_line) add_newline(sb, indent);

		#ifdef DEBUG_MODE
			if (DO_COLOUR()) sb_printf(sb, ANSI8("%hd;1;4"), PLIST_TAG_INFO[PLT_UNKNOWN].con_col);
			sb_addstr(sb, line_ni, line_len_ni);
			if (DO_COLOUR()) sb_addlit(sb, RESET);
		#else
			sb_addstr(sb, line_ni, line_len_ni);
		#endif

		return 0;
	}

	/* —— determine tag type ————————————————————————————————————————— */

	const char *const tag_opn_beg = line_ni + 1 + is_end;

	size_t tag_len = 0;
	const PLTagType tag_type = get_tag_type(&tag_len, tag_opn_beg);

	if (tag_type == PLT_UNKNOWN || tag_len == 0) {
		debug(ERROR, "`get_tag_type()` failed to get a valid tag type - line: `%.*s`", (int)line_len, line);
		return 0;
	}

	/* —— add pre-tag padding ———————————————————————————————————————— */

	if (!this_is_cont_line) add_newline(sb, indent);
	else sb_addchr(sb, ' ');

	/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

	/* —— <true/> / <false/> ————————————————————————————————————————— */
	// note: this can technically also be any other tag type, but it's _usually_ true/false

	if (tag_opn_beg[tag_len] == '/' && tag_opn_beg[tag_len + 1] == '>') {
		assert(&tag_opn_beg[tag_len + 2] == LINE_END, "the entire line should consist of only this tag");
		add_tag(sb, tag_type, NULL, 0, PRINT_SELF_TAG);
		return 0;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const tag_opn_end = tag_opn_beg + tag_len;

	/* —— non-standard tag ——————————————————————————————————————————— */

	if (*tag_opn_end != '>') { // likely `<plist version="1.0">`

		// if it isn't `<plist version=...`, it's a completely unknown tag format
		if (memcmp(&tag_opn_beg[tag_len], " version=\"", STRLEN(" version=\"")) != 0) {
			debug(WARNING, "unknown tag format - line: `%.*s`", (int)line_len, line);
			sb_addstr(sb, line_ni, line_len_ni);

			return 0;
		}

		/* —— <plist> ——————————————————————— */

		assert(!this_is_cont_line);

		const char *const version_beg = &tag_opn_beg[tag_len + STRLEN(" version=\"")];
		const char *const version_end = strchr(version_beg, '"');
		const int		  version_len = version_end - version_beg;

		if (version_end == NULL || version_len == 0) {
			debug(WARNING, "couldn't find plist version - line: `%.*s`", (int)line_len, line);
			sb_addstr(sb, line_ni, line_len_ni);

			return 0;
		}

		add_tag(sb, tag_type, version_beg, version_len, PRINT_PLIST_OPEN);
		return 0;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *tag_cls_beg = (const char*)memmem(tag_opn_end + 1, LINE_END - tag_opn_end, "</", 2);

	/* —— <string> ——————————————————————————————————————————————————— */

	// this handles single-line and multi-line strings
	if (tag_type == PLT_string) {
		assert(!is_end,
			"given that we parse an entire `<string>...</string>` construct in one go, "
			"we should never be able to naturally encounter a closing `</string>` tag on its own"
		);

		/* —— get string bounds —————————————————————————————————————————— */

		const char *const str_cont_beg = tag_opn_end + 1;

		// find the closing `</string>` tag, no matter which line it's on
		tag_cls_beg = memmem(str_cont_beg, PLIST_END - tag_opn_end, "</string>", STRLEN("</string>"));

		if (tag_cls_beg == NULL) {
			debug(ERROR, "couldn't find closing `</string>` tag - line: `%.*s`", (int)line_len, line);
			// print everything between `str_cont_beg` (inclusive) and `LINE_END` (exclusive)
			add_tag(sb, tag_type, str_cont_beg, LINE_END - str_cont_beg, PRINT_OPEN_TAG);
			return 0;
		}

		/* —————————————————————————————————— */

		assert(str_cont_beg <= tag_cls_beg);

		const size_t	  str_cont_len = tag_cls_beg  - str_cont_beg;
		const char *const str_cont_end = str_cont_beg + str_cont_len;

		const size_t return_value = (str_cont_end + STRLEN("</string>")) - LINE_END;

		/* —— add newline & opening tag —————————————————————————————————— */

		// if no newline has been printed, && the string contains a newline,
		//	then print a newline with indentation
		if (this_is_cont_line && memchr(str_cont_beg, '\n', str_cont_len) != NULL)
			add_newline(sb, indent);
		add_tag(sb, tag_type, NULL, 0, PRINT_OPEN_TAG); // print the opening `<string>` tag

		/* ——————————————————————————————————————————————————————————————— */

		// figure out if there are any `&esc;` escape sequences or newlines in the string
		const char *esc_beg = str_cont_beg + strcspn(str_cont_beg, "&\n");
		// const char *esc_beg = memchr(str_cont_beg, '&', str_cont_len);

		/* —— return - no escape in string ——————————————————————————————— */

		// if there aren't any escapes/newlines, or we're not printing in colour,
		//	then just print the string's contents & closing tag as normal
		if (*esc_beg == '\0' || esc_beg >= str_cont_end) {
			add_tag(sb, tag_type, str_cont_beg, str_cont_len, PRINT_CLOSE_TAG);
			return return_value;
		}

		/* —— find & colour escapes —————————————————————————————————————— */

		// otherwise, find, highlight, and colour the escape sequences
		const char *esc_end = str_cont_beg;

		// while we can find an escape, && while that escape is still in bounds
		while (*esc_beg != '\0' && (esc_beg < str_cont_end && esc_end < str_cont_end)) {

			// print from the end of the last escape to the beginning of this escape
			if ((ptrdiff_t)(esc_beg - esc_end) > 0L) {
				if (DO_COLOUR()) sb_printf(sb, ANSI8("%hd"), PLIST_TAG_INFO[PLT_string].con_col);
				sb_addstr(sb, esc_end, esc_beg - esc_end);
			}

			if (*esc_beg == '&') {
				// find the end of this escape
				esc_end = (const char*)memchr(esc_beg, ';', str_cont_end - esc_beg) + STRLEN(";");

				// if we couldn't find the end of the escape, break, and print the rest of the line as normal
				if (esc_end == NULL) {
					debug(ERROR, "unterminated escape - line: `%.*s`", (int)line_len, line);
					esc_end = esc_beg;
					break;
				}

				// print this escape
				if (DO_COLOUR()) sb_printf(sb, ANSI8("%hd"), ESCAPE_SEQ_COL);
				sb_addstr(sb, esc_beg, esc_end - esc_beg);

			} else {
				assert(*esc_beg == '\n');

				// this makes sure that strings with embedded newlines don't get un-indented
				esc_end = esc_beg + STRLEN("\n");
				add_newline(sb, indent);
			}

			// find the beginning of the next escape
			esc_beg = esc_end + strcspn(esc_end, "&\n");
		}

		if ((ptrdiff_t)(str_cont_end - esc_end) > 0) {
			// print from the end of the final escape to the end of the string's contents
			if (DO_COLOUR()) sb_printf(sb, ANSI8("%hd"), PLIST_TAG_INFO[PLT_string].con_col);
			sb_addstr(sb, esc_end, str_cont_end - esc_end);
		}

		/* —— add closing tag & return ——————————————————————————————————— */

		// finally, print the closing `</string>` tag
		add_tag(sb, tag_type, NULL, 0, PRINT_CLOSE_TAG);

		return return_value;
	}

	/* —— multiline —————————————————————————————————————————————————— */

	// if `</tag>` doesn't appear in this line, it's a multi-line definition (usually, `array`, `dict`, or `data`)
	if (tag_cls_beg == NULL) {
		if (this_is_cont_line) add_newline(sb, indent);

		assert(tag_type == PLT_plist
			|| tag_type == PLT_array
			|| tag_type == PLT_dict
			|| tag_type == PLT_data
		);

		add_tag(sb, tag_type, NULL, 0, is_end ? PRINT_CLOSE_TAG : PRINT_OPEN_TAG);

		// we only want to continue parsing tags that are _opening_ `<data>` tags
		if (is_end || tag_type != PLT_data) return 0;

		/* —— <data> ————————————————————————————————————————————————————— */

		if (tag_type == PLT_data) {
			return process_data_tag(sb, PLIST_END, BUF_REMAINING, LINE_END, indent, line_ni, line_len_ni);
		}
	}

	/* —— determine tag bounds ——————————————————————————————————————— */

	assert(*(tag_cls_beg + STRLEN("</")	 + tag_len)	== '>');
	assert(	 tag_cls_beg + STRLEN("</>") + tag_len	== LINE_END);

	const char *const tag_contents = tag_opn_end + 1;
	const int tag_content_len = tag_cls_beg - tag_contents;

	/* —— <generic> —————————————————————————————————————————————————— */

	add_tag(sb, tag_type, tag_contents, tag_content_len, PRINT_BOTH_TAGS);

	/* —— cleanup & return ——————————————————————————————————————————— */

	if (tag_type == PLT_key) next_is_cont_line = true;
	return 0;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ── ── format_plist() ── ───────────────────────────────────────────────────────────────────────────────────────── */

StringBuilder format_plist(const char *const plist, const size_t pl_len) {

	StringBuilder sb = sb_init(pl_len);

	const char *const PL_END = plist + pl_len;

	const char *line_beg = plist;
	const char *line_end = plist;

	// reset the `add_newline` function to tell it that
	//	the next line it sees will be the first line of the plist
	add_newline(NULL, (size_t)-1);

	/* —— process lines —————————————————————————————————————————————— */

	while (( line_end = memchr(line_beg, '\n', PL_END - (line_end + 1)) )) {
		const size_t line_len = line_end - line_beg;
		const size_t offset = process_line(sb, line_beg, line_len, PL_END);

		line_beg = line_end + offset + STRLEN("\n");
	}

	// if the last line doesn't end in a newline, then make sure the rest of the buffer has been processed
	process_line(sb, line_beg, PL_END - line_beg, PL_END);

	/* —— cleanup & return ——————————————————————————————————————————— */

	return sb;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// spell:ignoreRegexp /(?<=%)[hl]*[udcs]/g
