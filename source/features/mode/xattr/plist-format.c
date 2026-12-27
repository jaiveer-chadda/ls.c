/// @file features/mode/xattr/plist-format.c

#include <stdio.h>
#include <string.h>

#include "malloc.h"
#include "strings.h"
#include "debugging.h"
#include "strbuilder.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define PLIST_TYPE_TABLE \
	X( plist	) \
	X( array	) \
	X( dict		) \
	X( key		) \
	\
	X( data		) \
	X( date		) \
	X( real		) \
	X( true		) \
	X( false	) \
	X( string	) \
	X( integer	) \
/**/

#define PL_TAG_MAXLEN STRLEN("integer")

#define X(type) PLT_##type,
typedef enum PListTagType {
	PLIST_TYPE_TABLE
	PLT_COUNT,
	PLT_UNKNOWN = PLT_COUNT
} PListTagType;
#undef X

#define X(type) [PLT_##type] = #type,
static const char PLIST_TAG_STRS[PLT_COUNT + 1][PL_TAG_MAXLEN + 1] = {
	PLIST_TYPE_TABLE
	[PLT_UNKNOWN] = "CNT/UNK"
};
#undef X

#define X(type) [PLT_##type] = STRLEN(#type),
static const size_t PLIST_TAG_LENS[PLT_COUNT] = { PLIST_TYPE_TABLE };
#undef X

static const uint8_t PLIST_TAG_COLS[PLT_COUNT + 1] = {
	[PLT_plist	] =	 13	, // \e[095m
	[PLT_array	] =	 11	, // \e[093m
	[PLT_dict	] =	  9	, // \e[091m
	[PLT_key	] =	 12	, // \e[094m

	[PLT_data	] =	  5	, // \e[035m
	[PLT_date	] =	  4	, // \e[034m
	[PLT_real	] =	216	, // ›FFAB81
	[PLT_true	] =	  2	, // \e[032m
	[PLT_false	] =	  1	, // \e[031m
	[PLT_string	] =	 10	, // \e[092m
	[PLT_integer] =	216	, // ›FFAB81
	[PLT_UNKNOWN] =	125	, // ›BD0060
};

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define SPACES	" \t"
#define IFS		" \t\n"
#define INDENT_SIZE 4

#define DATA_PRINT_LINE_LEN 120

/* ——————————————————————————————————————————————————————————————— */

#define fnwrite(ptr, nitems) \
	fwrite((ptr), sizeof((ptr)[0]), (nitems), stdout)

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline PListTagType get_tag_type(size_t *const p_tag_len, const char *const tag_begin) {
	#define X(type) \
		if (memcmp(tag_begin, (#type), ( *p_tag_len = PLIST_TAG_LENS[PLT_##type] )) == 0) return (PLT_##type);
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
	const size_t line_len_ni = line_len - indent; // note: "ni" == "no indent"
	const char *const line_ni = line + indent;

	// if the line only contains whitespace, skip it
	if (line_len_ni == 0 || *line_ni == '\n') return 0;

	/* ——————————————————————————————————————————————————————————————— */

	const bool is_tag = line_ni[0] == '<';
	const bool is_end = line_ni[1] == '/';

	// a line that isn't a tag, and isn't part of `<data>`
	if (!is_tag) {
		// debug(ERROR, "\ncompletely unknown line encountered: `%.*s`", (int)line_len, line);

		if (!this_is_cont_line) print_newline(indent);
		fnwrite(line_ni, line_len_ni);

		return 0;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const tag_opn_beg = line_ni + 1 + is_end;

	size_t tag_len = 0;
	const PListTagType tag_type = get_tag_type(&tag_len, tag_opn_beg);

	if (tag_type == PLT_UNKNOWN || tag_len == 0) { /*TEMP*/ debug(WARNING, ""); return 0; }

	/* ——————————————————————————————————————————————————————————————— */

	const char *const tag_string = PLIST_TAG_STRS[tag_type];
	const uint8_t	  tag_colour = PLIST_TAG_COLS[tag_type];

	/* ——————————————————————————————————————————————————————————————— */

	if (!this_is_cont_line) print_newline(indent);
	else putchar(' ');

	/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

	/* —— <true/> / <false/> ————————————————————————————————————————— */

	if (tag_opn_beg[tag_len] == '/' && tag_opn_beg[tag_len + 1] == '>') {
		assert(&tag_opn_beg[tag_len + 2] == LINE_END);

		printf("\33[2;38;5;%hdm<\33[22m%s\33[2m/>\33[m", tag_colour, tag_string);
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

		/*TODO*/
		printf( "\33[2;38;5;%hhum"	"<"
				"\33[22m"			"plist"
				"\33[m"				" version"
				"\33[38;5;%hhum"	"="
				"\33[2;38;5;%hhum"	"\""
				"\33[;38;5;%hhum"	"%.*s"
				"\33[2;38;5;%hhum"	"\""
				"\33[38;5;%hhum"	">"
				"\33[m",
			PLIST_TAG_COLS[PLT_plist ],	// <
			14,  /* \e[96m */			// =
			PLIST_TAG_COLS[PLT_string],	// "
			PLIST_TAG_COLS[PLT_real	 ],	// 1.0
			version_len, version_beg,
			PLIST_TAG_COLS[PLT_string],	// "
			PLIST_TAG_COLS[PLT_plist ]	// >
		);

		return 0;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const tag_cls_beg = (const char*)memmem(tag_opn_end + 1, LINE_END - tag_opn_end, "</", 2);

	/* —— multiline —————————————————————————————————————————————————— */

	// if `</tag>` doesn't appear in this line, it's a multi-line definition (usually, `array`, `dict`, or `data`)
	if (tag_cls_beg == NULL) {
		if (this_is_cont_line) print_newline(indent);

		/*TODO*/
		printf("\33[2;38;5;%hhum<%s\33[22m%s\33[2m>\33[m",
			tag_colour,
			is_end ? "/" : "",
			tag_string
		);

		// we only want to continue parsing tags that are _opening_ `<data>` tags
		if (tag_type != PLT_data || is_end) return 0;

		/* —— <data> ————————————————————————————————————————————————————— */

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

		next_is_cont_line = false;
		/*r]FIXME  */
		return (data_end - line) + 1 - STRLEN("</data>") - indent - STRLEN("\n");
	}

	/* ——————————————————————————————————————————————————————————————— */

	assert(*(tag_cls_beg + STRLEN("</")	 + tag_len)	== '>');
	assert(	 tag_cls_beg + STRLEN("</>") + tag_len	== LINE_END);

	const char *const tag_contents = tag_opn_end + 1;
	const int tag_content_len = tag_cls_beg - tag_contents;

	/* —— <key> —————————————————————————————————————————————————————— */

	/*TODO*/
	if (tag_type == PLT_key) {
		printf(	"\33[2;34m<\33[22mkey\33[2m>"
				"\33[;38;5;%hhdm%.*s"
				"\33[2;34m</\33[22mkey\33[2m>"
				"\33[m",
			PLIST_TAG_COLS[PLT_key],
			tag_content_len, tag_contents
		);

		next_is_cont_line = true;
		return 0;
	}

	/* —— generic ———————————————————————————————————————————————————— */

	// 225 = #FFD5FF

	/*TODO*/
	printf(	"\33[2;38;5;225m<\33[22m%s\33[2m>"
			"\33[;38;5;%hhum%.*s"
			"\33[2;38;5;225m</\33[22m%s\33[2m>"
			"\33[m",
		tag_string,
		tag_colour, tag_content_len, tag_contents,
		tag_string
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
		const size_t offset = process_line(line_beg, line_end - line_beg, PL_END);
		line_beg = line_end + 1 + offset;
	}

	process_line(line_beg, PL_END - line_beg, PL_END);

	/* ——————————————————————————————————————————————————————————————— */

	return plist;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// spell:ignoreRegexp /(?<=›)[A-Z\d]{6}\b|(?<=%)[hl]*[udcs]/g
