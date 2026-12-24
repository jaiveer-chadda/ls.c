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

static inline void process_line(const char *const line, const size_t line_len) {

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

	/*TEMP*/ if (!is_tag) return;

	const char *const tag_opn_beg = line_ni + 1 + is_end;

	size_t tag_len = 0;
	const PListTagType tag_type = get_tag_type(&tag_len, tag_opn_beg);

	if (tag_type == PLT_UNKNOWN || tag_len == 0) { /*TEMP*/ debug(WARNING, ""); return; }

	/* ——————————————————————————————————————————————————————————————— */

	// /*DBUG*/ printf("%-2s%-8s│ ", is_end ? "!" : "", PLIST_TAG_STRS[tag_type]);
	/*DBUG*/ putspaces(INDENT_SIZE * indent);

	/* ——————————————————————————————————————————————————————————————— */

	if (tag_opn_beg[tag_len] == '/' && tag_opn_beg[tag_len + 1] == '>') {
		assert(&tag_opn_beg[tag_len + 2] == LINE_END);
		assert(tag_type == PLT_true || tag_type == PLT_false);

		switch (tag_type) {
			case PLT_true : puts("\33[2;32m<\33[22mtrue" "\33[2m/>\33[m"); break;
			case PLT_false: puts("\33[2;31m<\33[22mfalse""\33[2m/>\33[m"); break;
			default: __builtin_unreachable();
		}
		return;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const tag_opn_end = &tag_opn_beg[tag_len];

	if (*tag_opn_end == '>') {
		const char *const tag_cls_beg = (const char*)memmem(tag_opn_end + 1, LINE_END - tag_opn_end, "</", 2);

		// if `</tag>` appears in this line
		if (tag_cls_beg != NULL) {
			assert(*(tag_cls_beg + STRLEN("</")	 + tag_len)	== '>');
			assert(	 tag_cls_beg + STRLEN("</>") + tag_len	== LINE_END);

			printf(	"\33[2;94m<\33[22m%s\33[2m>"
					"\33[;92m%.*s"
					"\33[2;94m</\33[22m%s\33[2m>"
					"\33[m\n",
				PLIST_TAG_STRS[tag_type],
				(int)(tag_cls_beg - tag_opn_end - 1),
				tag_opn_end + 1,
				PLIST_TAG_STRS[tag_type]
			);

		} else {
			/*DBUG*/ fwrite(line_ni, 1, line_len_ni, stdout);
			/*DBUG*/ putchar('\n');
		}

	/* ——————————————————————————————————————————————————————————————— */

	} else { // likely `<plist version="1.0">`
		/*DBUG*/ fwrite(line_ni, 1, line_len_ni, stdout);
		/*DBUG*/ putchar('\n');
	}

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
