/// @file features/mode/xattr/plist/plist-format.c

#include <stdio.h>
#include <string.h>

#include "malloc.h"
#include "strings.h"
#include "debugging.h"
#include "strbuilder.h"
#include "options/options.h"

#include "_plist_format.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define fnwrite(ptr, nitems) \
	fwrite((ptr), sizeof((ptr)[0]), (nitems), stdout)

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline PLTagType get_tag_type(size_t *const p_tag_len, const char *const tag_begin) {
	#define X(type, ...) \
		if (memcmp(tag_begin, (#type), ( *p_tag_len = STRLEN(#type) )) == 0) return (PLT_##type);
	PLIST_TYPE_TABLE
	#undef X

	*p_tag_len = 0;
	return PLT_UNKNOWN;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline void print_newline(const size_t indent) {
	const size_t space_count = INDENT_SIZE * indent;

	flockfile(stdout);

	putc_unlocked('\n', stdout);
	for (size_t i = 0; i < space_count; i++) {
		putc_unlocked(' ', stdout);
	}

	funlockfile(stdout);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline size_t process_data_tag(
	const char *const PLIST_END	, const size_t BUF_REMAINING,
	const char *const LINE_END	, const size_t indent,
	const char *const line_ni	, const size_t line_len_ni
) {
	assert(line_len_ni == STRLEN("<data>"));
	assert(memcmp(line_ni, "<data>", line_len_ni) == 0);

	// the `<data>` tag's contents begin at `LINE_END`,
	//	and we have `BUF_REMAINING` bytes from the end of `<data>` to the end of the (entire) buffer
	const char *const data_cls_tag = memmem(LINE_END, BUF_REMAINING, "</data>", STRLEN("</data>"));
	assert(data_cls_tag != NULL);

	// the _tag_'s contents might begin at `LINE_END`,
	//	but the actual 64b data begins at the first non-space/tab/NL character after the `<data>` tag
	const char *const data_begin = LINE_END + strspn(LINE_END, IFS);
	assert(*data_begin != '\0');

	/* —————————————————————————————————— */

	// find the first character before `</data>` that isn't whitespace
	const char *chr = data_cls_tag;
	while (!memchr(IFS, *(chr--), STRLEN(IFS))); // while (*chr not in IFS)
	const char *const data_end = chr - 1;

	assert(data_begin < data_end, "if this isn't true, `data_len` will end up being negative");

	const size_t data_len = data_end - data_begin;
	assert(data_len != 0);

	/* —————————————————————————————————— */

	const char *data_line_beg = data_begin;
	const char *data_line_end = NULL;
	size_t		data_line_len = 0;

	StringBuilder sb = sb_init(data_len);

	while (data_line_end < data_end) {
		const size_t buf_remaining = PLIST_END - data_line_beg;

		data_line_end = memchr(data_line_beg, '\n', buf_remaining);
		data_line_len = data_line_end - data_line_beg;

		sb_addstr(sb, data_line_beg, data_line_len);

		data_line_beg = data_line_end + STRLEN("\n") + indent;
	}

	/* —————————————————————————————————— */

	const size_t raw_data_len  = sb_length(sb);
	const char *const raw_data = sb_strptr(sb);
	const char *const raw_data_end = raw_data + raw_data_len;

	const size_t lines_to_print = raw_data_len / DATA_PRINT_LINE_LEN;

	for (size_t lines_printed = 0; lines_printed <= lines_to_print; lines_printed++) {
		const char *const line_begin = raw_data + (lines_printed * DATA_PRINT_LINE_LEN);

		const size_t bytes_left = raw_data_end - line_begin;
		const bool is_last_line = bytes_left < DATA_PRINT_LINE_LEN;

		const size_t bytes_to_print = is_last_line ? bytes_left : DATA_PRINT_LINE_LEN;

		print_newline(indent + 1);
		fnwrite(line_begin, bytes_to_print);
	}

	sb_free(sb);

	/* —————————————————————————————————— */

	// this number should point to the newline before `\t</data>`
	//	it technically represents the number of bytes parsed, but it's easier to think of it as a pointer
	return data_end - LINE_END;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline size_t process_line(const char *const line, const size_t line_len, const char *const PLIST_END) {

	static bool next_is_cont_line = false;
	const  bool this_is_cont_line = next_is_cont_line;
	next_is_cont_line = false;

	/* ——————————————————————————————————————————————————————————————— */

	if (line_len == 0) return 0;

	const char *const LINE_END = line + line_len;
	const size_t BUF_REMAINING = PLIST_END - LINE_END;

	/* ——————————————————————————————————————————————————————————————— */

	// find the first non-space character in `line`
	const size_t indent = strspn(line, SPACES);
	const size_t line_len_ni  = line_len - indent; // note: "ni" == "no indent"
	const char *const line_ni = line + indent;

	// if the line only contains whitespace, skip it
	if (line_len_ni == 0 || line_ni[0] == '\n') {
		debug(INFO, "empty line in plist");
		return 0;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const bool is_tag = line_ni[0] == '<';
	const bool is_end = line_ni[1] == '/';

	// a line that isn't a tag, and isn't part of a multiline `<data>` or `<string>` construct
	if (!is_tag) {
		// debug(ERROR, "\ncompletely unknown line encountered: `%.*s`", (int)line_len, line);
		if (!this_is_cont_line) print_newline(indent);

		#ifdef DEBUG_MODE
			printf(ANSI8("%hd;1;4"), PLIST_TAG_INFO[PLT_UNKNOWN].con_col);
			fnwrite(line_ni, line_len_ni);
			fputs("\33[m", stdout);
		#else
			fnwrite(line_ni, line_len_ni);
		#endif

		return 0;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const tag_opn_beg = line_ni + 1 + is_end;

	size_t tag_len = 0;
	const PLTagType tag_type = get_tag_type(&tag_len, tag_opn_beg);
	const PLTagInfo tag_info = PLIST_TAG_INFO[tag_type];
	if (tag_type == PLT_UNKNOWN || tag_len == 0) { /*TEMP*/ debug(WARNING, ""); return 0; }

	/* ——————————————————————————————————————————————————————————————— */

	if (!this_is_cont_line) print_newline(indent);
	else putchar(' ');

	/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

	/* —— <true/> / <false/> ————————————————————————————————————————— */

	// note: this can technically also be any other tag type, but it's _usually_ true/false

	if (tag_opn_beg[tag_len] == '/' && tag_opn_beg[tag_len + 1] == '>') {
		assert(&tag_opn_beg[tag_len + 2] == LINE_END);

		printf(ANSI8("%hd;2") "<%s%s%s/>" "%s",
			tag_info.con_col,
			ANSI(NODIM), tag_info.string, ANSI(DIM),
			RESET
		);
		return 0;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const tag_opn_end = &tag_opn_beg[tag_len];

	/* —— non-standard tag ——————————————————————————————————————————— */

	if (*tag_opn_end != '>') { // likely `<plist version="1.0">`
		assert(!this_is_cont_line);

		// completely unknown tag format
		if (memcmp(&tag_opn_beg[tag_len], " version=\"", STRLEN(" version=\"")) != 0) {
			debug(WARNING, "unknown tag format");
			fnwrite(line_ni, line_len_ni);

			return 0;
		}

		/* —— <plist> ——————————————————————— */

		const char *const version_beg = &tag_opn_beg[tag_len + STRLEN(" version=\"")];
		const char *const version_end = strchr(version_beg, '"');
		const int		  version_len = version_end - version_beg;

		if (version_end == NULL || version_len == 0) {
			debug(WARNING, "couldn't find plist version");
			fnwrite(line_ni, line_len_ni);

			return 0;
		}

		printf( ANSI8("%hd;2" )	"<"
				"%s"			"plist "
				"%s"			"version"
				ANSI8("%hd"	  )	"="
				ANSI8("%hd;2" )	"\""
				ANSI8("%hd","")	"%.*s"
				ANSI8("%hd;2" )	"\""
				ANSI8("%hd"	  )	">"
				"%s",
			PLIST_TAG_INFO[PLT_plist ].tag_col,	// <
			ANSI(NODIM),						// plist
			RESET,								// version
			EQUALS_SIGN_COL,					// =
			PLIST_TAG_INFO[PLT_string].con_col,	// "
			PLIST_TAG_INFO[PLT_real	 ].con_col,	// 1.0
			version_len, version_beg,
			PLIST_TAG_INFO[PLT_string].con_col,	// "
			PLIST_TAG_INFO[PLT_plist ].tag_col,	// >
			RESET
		);

		return 0;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *tag_cls_beg = (const char*)memmem(tag_opn_end + 1, LINE_END - tag_opn_end, "</", 2);

	/* —— multiline —————————————————————————————————————————————————— */

	// if `</tag>` doesn't appear in this line, it's a multi-line definition (usually, `array`, `dict`, or `data`)
	if (tag_cls_beg == NULL) {
		if (this_is_cont_line) print_newline(indent);

		assert(tag_type == PLT_plist
			|| tag_type == PLT_array
			|| tag_type == PLT_dict
			|| tag_type == PLT_data
			|| tag_type == PLT_string
		);

		printf(	ANSI8("%hd;2") "<%s%s%s%s>" "%s",
			tag_info.tag_col,
			is_end ? "/" : "", ANSI(NODIM), tag_info.string, ANSI(DIM),
			RESET
		);

		// we only want to continue parsing tags that are _opening_ `<data>`/`<string`> tags
		if (is_end || !(tag_type == PLT_string || tag_type == PLT_data)) return 0;

		/* —— <data> ————————————————————————————————————————————————————— */

		if (tag_type == PLT_data) {
			return process_data_tag(PLIST_END, BUF_REMAINING, LINE_END, indent, line_ni, line_len_ni);
		}

		/* —— <string> (multiline) ——————————————————————————————————————— */

		// the opening `<string>` tag has already been printed

		const char *const str_cont_beg = tag_opn_end + 1;

		tag_cls_beg = memmem(str_cont_beg, PLIST_END - tag_opn_end, "</string>", STRLEN("</string>"));

		if (tag_cls_beg == NULL) {
			debug(ERROR, "couldn't find closing `</string>` tag");
			// print everything between `str_cont_beg` (inclusive) and `LINE_END` (exclusive)
			fnwrite(str_cont_beg, LINE_END - str_cont_beg);
			return 0;
		}

		/* —————————————————————————————————— */

		assert(str_cont_beg <= tag_cls_beg);
		const size_t	  str_cont_len = tag_cls_beg  - str_cont_beg;
		const char *const str_cont_end = str_cont_beg + str_cont_len;

		printf(	ANSI8("%hd")	"%.*s"
				ANSI8("%hd;2")	"</%sstring%s>" "%s",
			tag_info.con_col, (int)str_cont_len, str_cont_beg,
			tag_info.tag_col, ANSI(NODIM), ANSI(DIM), RESET
		);

		/* —————————————————————————————————— */

		/// @todo implement parsing of multiline `<string>` tags
		return (str_cont_end + STRLEN("</string>")) - LINE_END;
	}

	/* ——————————————————————————————————————————————————————————————— */

	assert(*(tag_cls_beg + STRLEN("</")	 + tag_len)	== '>');
	assert(	 tag_cls_beg + STRLEN("</>") + tag_len	== LINE_END);

	const char *const tag_contents = tag_opn_end + 1;
	const int tag_content_len = tag_cls_beg - tag_contents;

	/* —— <key> —————————————————————————————————————————————————————— */

	if (tag_type == PLT_key) {
		printf(	ANSI8("%hd;2")	"<%skey%s>"
				ANSI8("%hd","")	"%.*s"
				ANSI8("%hd;2")	"</%skey%s>" "%s",
			tag_info.con_col, ANSI(NODIM), ANSI(DIM),
			tag_info.tag_col,
			tag_content_len, tag_contents,
			tag_info.con_col, ANSI(NODIM), ANSI(DIM), RESET
		);

		next_is_cont_line = true;
		return 0;
	}

	/* —— generic ———————————————————————————————————————————————————— */

	printf(	ANSI8("%hd;2")	"<%s%s%s>"
			ANSI8("%hd","")	"%.*s"
			ANSI8("%hd;2")	"</%s%s%s>" "%s",
		tag_info.tag_col, ANSI(NODIM), tag_info.string, ANSI(DIM),
		tag_info.con_col, tag_content_len, tag_contents,
		tag_info.tag_col, ANSI(NODIM), tag_info.string, ANSI(DIM), RESET
	);

	/* ——————————————————————————————————————————————————————————————— */

	return 0;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

const char *format_plist(const char *const plist, const size_t pl_len) {

	// maybe make this file-static?
	const char *const PL_END = plist + pl_len;

	/* ——————————————————————————————————————————————————————————————— */

	const char *line_beg = plist;
	const char *line_end = plist;

	while (( line_end = memchr(line_beg, '\n', PL_END - (line_end + 1)) )) {
		const size_t line_len = line_end - line_beg;
		const size_t offset = process_line(line_beg, line_len, PL_END);

		line_beg = line_end + offset + STRLEN("\n");
	}

	// if the last line doesn't end in a newline, then make sure the rest of the buffer has been processed
	process_line(line_beg, PL_END - line_beg, PL_END);
	putchar('\n');

	/* ——————————————————————————————————————————————————————————————— */

	/*TEMP*/ // exit(0);
	/*TEMP*/ return NULL;
	return plist;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// spell:ignoreRegexp /(?<=%)[hl]*[udcs]/g
