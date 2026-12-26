/// @file features/mode/xattr/plist-format.c

#include <stdio.h>
#include <string.h>

#include "malloc.h"
#include "strings.h"
#include "debugging.h"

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

#define PLIST_STR_MAXLEN STRLEN("integer")

#define X(type) PLT_##type,
typedef enum PListTagType {
	PLIST_TYPE_TABLE
	PLT_COUNT,
	PLT_UNKNOWN = PLT_COUNT
} PListTagType;
#undef X

#define X(type) [PLT_##type] = #type,
static const char PLIST_TAG_STRS[PLT_COUNT + 1][PLIST_STR_MAXLEN + 1] = {
	PLIST_TYPE_TABLE
	[PLT_UNKNOWN] = "CNT/UNK"
};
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

#define IFS " \t"
#define INDENT_SIZE 4

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline PListTagType get_tag_type(size_t *const p_tag_len, const char *const tag_begin) {
	#define X(type) \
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

	/* —————————————————————————————————— */

	// printf("\n%*s", (int)(INDENT_SIZE * indent), "");
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline void process_line(const char *const line, const size_t line_len) {

	static bool next_is_cont_line = false;
	const  bool this_is_cont_line = next_is_cont_line;
	next_is_cont_line = false;

	/* ——————————————————————————————————————————————————————————————— */

	if (line_len == 0) return;

	const char *const LINE_END = line + line_len;

	/* ——————————————————————————————————————————————————————————————— */

	// find the first non-space character in `line`
	const size_t indent = strspn(line, IFS);
	const size_t line_len_ni = line_len - indent; // note: "ni" == "no indent"
	const char *const line_ni = line + indent;

	// if the line only contains whitespace, skip it
	if (line_len_ni == 0 || *line_ni == '\n') return;

	/* ——————————————————————————————————————————————————————————————— */

	const bool is_tag = line_ni[0] == '<';
	const bool is_end = line_ni[1] == '/';

	// part of `<data>`
	if (!is_tag) {
		if (!this_is_cont_line) print_newline(indent);
		next_is_cont_line = true;

		fwrite(line_ni, 1, line_len_ni, stdout);
		return;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const tag_opn_beg = line_ni + 1 + is_end;

	size_t tag_len = 0;
	const PListTagType tag_type = get_tag_type(&tag_len, tag_opn_beg);

	if (tag_type == PLT_UNKNOWN || tag_len == 0) { /*TEMP*/ debug(WARNING, ""); return; }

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
		assert(tag_type == PLT_true || tag_type == PLT_false);

		printf("\33[2;38;5;%hdm<\33[22m%s\33[2m/>\33[m", tag_colour, tag_string);
		return;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const tag_opn_end = &tag_opn_beg[tag_len];

	/* —— <plist> ———————————————————————————————————————————————————— */

	if (*tag_opn_end != '>') { // likely `<plist version="1.0">`
		assert(!this_is_cont_line);

		// completely unknown tag format
		if (memcmp(&tag_opn_beg[tag_len], " version=\"", STRLEN(" version=\"")) != 0) {
			debug(WARNING, "unknown tag format");

			fwrite(line_ni, 1, line_len_ni, stdout);
			return;
		}

		/* —————————————————————————————————— */

		// `<plist version="1.0">`

		const char *const version_beg = &tag_opn_beg[tag_len + STRLEN(" version=\"")];
		const char *const version_end = strchr(version_beg, '"');
		const int		  version_len = version_end - version_beg;

		if (version_end == NULL || version_len == 0) {
			debug(WARNING, "couldn't find plist version");
			fwrite(line_ni, 1, line_len_ni, stdout);
			return;
		}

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

		return;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const tag_cls_beg = (const char*)memmem(tag_opn_end + 1, LINE_END - tag_opn_end, "</", 2);

	/* —— multiline —————————————————————————————————————————————————— */

	// if `</tag>` doesn't appear in this line, it's a multi-line definition (usually, `array`, `dict`, or `data`)
	if (tag_cls_beg == NULL) {
		if (this_is_cont_line) print_newline(indent);

		printf("\33[2;38;5;%hhum<%s\33[22m%s\33[2m>\33[m",
			tag_colour,
			is_end ? "/" : "",
			tag_string
		);
		return;
	}

	/* ——————————————————————————————————————————————————————————————— */

	assert(*(tag_cls_beg + STRLEN("</")	 + tag_len)	== '>');
	assert(	 tag_cls_beg + STRLEN("</>") + tag_len	== LINE_END);

	const char *const tag_contents = tag_opn_end + 1;
	const int tag_content_len = tag_cls_beg - tag_contents;

	/* —— <key> —————————————————————————————————————————————————————— */

	if (tag_type == PLT_key) {
		printf(	"\33[2;34m<\33[22mkey\33[2m>"
				"\33[;38;5;%hhdm%.*s"
				"\33[2;34m</\33[22mkey\33[2m>"
				"\33[m",
			PLIST_TAG_COLS[PLT_key],
			tag_content_len, tag_contents
		);

		next_is_cont_line = true;
		return;
	}

	/* —— generic ———————————————————————————————————————————————————— */

	// 225 = #FFD5FF

	printf(	"\33[2;38;5;225m<\33[22m%s\33[2m>"
			"\33[;38;5;%hhum%.*s"
			"\33[2;38;5;225m</\33[22m%s\33[2m>"
			"\33[m",
		tag_string,
		tag_colour, tag_content_len, tag_contents,
		tag_string
	);

	/* ——————————————————————————————————————————————————————————————— */
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

const char *format_plist(const char *const input, const size_t inp_len) {

	const char *const INP_END = input + inp_len;

	/* ——————————————————————————————————————————————————————————————— */

	const char *line_beg = input;
	const char *line_end = input;

	while (( line_end = memchr(line_beg, '\n', INP_END - (line_end + 1)) )) {
		process_line(line_beg, line_end - line_beg);
		line_beg = line_end + 1;
	}

	process_line(line_beg, INP_END - line_beg);

	/* ——————————————————————————————————————————————————————————————— */

	exit(0);
	return input;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// spell:ignoreRegexp /(?<=›)[A-Z\d]{6}\b|(?<=%)[hl]*[udcs]/g
