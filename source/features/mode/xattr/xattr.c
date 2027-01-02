/// @file features/mode/xattr/xattr.c

#include <stdio.h>
#include <string.h>
#include <sys/xattr.h>

#include "_xattr.h"
#include "malloc.h"
#include "strings.h"
#include "debugging.h"
#include "strbuilder.h"
#include "output/output.h"
#include "options/options.h"

static const XATList XAT_DUMMY__ = {0};

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline StringBuilder parse_value(
	XattrType *const type, size_t *const width,
	const char *const name, const char *const value, const size_t name_len, const size_t value_len
) {
	// if `*width == -1`, it means that the formatted value contains a newline, therefore the width should be ignored
	*width = VAL_CONTAINS_NL;

	/* ——————————————————————————————————————————————————————————————— */

	// if the value begins with `bplist00`, it should be formatted as a plist
	if (strncmp(value, "bplist00", STRLEN("bplist00")) == 0) *type = XT_PLIST;
	// if the name (without any flags) is `com.apple.lastuseddate`, then use its custom formatter
	else if (strncmp(name, "com.apple.lastuseddate", name_len) == 0 && (value_len == LUD_DATA_LEN)) *type = XT_DATE;
	// use `macl`'s custom formatter (array of [flags & uuid])
	else if (strncmp(name, "com.apple.macl", name_len) == 0 && (value_len % MACL_DATA_LEN == 0)) *type = XT_MACL;
	// if the value is valid utf-8, then print it as a regular string
	else if (is_valid_utf8(value, value_len)) *type = XT_STR;
	// if nothing else matches, print the value as an array of bytes, capped at `BYTE_ARRAY_MAXLEN`
	else *type = XT_ARR;

	/* ——————————————————————————————————————————————————————————————— */

	switch (*type) {
		case XT_PLIST: return parse_bplist		(		value, value_len);
		case XT_DATE : return parse_lastuseddate(width,	value			);
		case XT_MACL : return parse_macl		(width,	value, value_len);
		case XT_STR	 : return parse_utf8_escaped(width,	value, value_len);
		case XT_ARR	 : return parse_byte_array	(width,	value, value_len);

		default: __builtin_unreachable();
	}
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/// @todo look into `ATTR_DIR_DATALENGTH` under `DIRECTORY ATTRIBUTES` in `getattrlist(2)`
///			I think it's the info about the recursive size of a directory

/* ——————————————————————————————————————————————————————————————— */

// @
XATList *checkXattr(const path_t path) {

	static bool xat_opts_set = false;
	static int XAT_OPTIONS = XATTR_NOFOLLOW;

	if (!xat_opts_set) {
		xat_opts_set = true;
		XAT_OPTIONS |= XAT_DO_COMP() * XATTR_SHOWCOMPRESSION;
	}

	/* ——————————————————————————————————————————————————————————————— */

	/* find the length of the string that wil contain the list of xattr names
	 *
	 * ---
	 *
	 * yes this is inefficient, cos I have to run the `listxattr` syscall twice, but frankly,
	 * I think it's the only way to determine how large the `name_list` buffer should be,
	 * without creating an arbitrarily-sized char array
	 *  (which I would have to `memcpy` later anyways, since I'll need to store the names somewhere)
	 *
	 * ---
	 *
	 * quote from `listxattr(2)`, which basically says that this is the intended way to do it:
	 * > If `namebuf` is set to `NULL`, the function returns the size of the list of extended attribute names.
	 * > This facility can be used to determine the size of a buffer sufficiently large to hold the names of the
	 * > attributes currently associated with `path`.
	 *
	 * ---
	 *
	 * I genuinely don't think there's a better solution.
	 *
	 */
	const ssize_t name_list_size = listxattr(path, NULL, 0, XAT_OPTIONS);

	// return early if there aren't any xattrs, or if we only care about
	//  their existence (to show the `@` after the mode str), rather than their names/values
	if (!LIST_XATS() || name_list_size <= 0) {
		return (XATList*)(name_list_size > 0 ? &XAT_DUMMY__ : NULL);
	}

	/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

	/// The raw, NULL-delimited list of names returned by `listxattr`.
	/// @note This could be on the stack, but I don't want to use VLAs, so it's being allocated on the heap instead.
	char *const name_list = emalloc(name_list_size); /* [alloc:name_list] - freed locally */
	const ssize_t new_list_size = listxattr(path, name_list, name_list_size, XAT_OPTIONS);

	if (new_list_size != name_list_size) {
		// I rly don't know if this would ever happen, but this check is here anyways, as a contingency
		debug(WARNING, "xattr lists for '%s' were different sizes between runs of `listxattr`", path);
		if (new_list_size <= 0) { efree(name_list); return NULL; }
	}

	/* ——————————————————————————————————————————————————————————————— */

	// the names we get in `name_list` are formatted as:
	//	"name1␀name2␀name3␀"
	//		  ^		^	  ^	 (note the nullbytes)
	// so we have to iterate through the `name_list` string to figure out where each of the names begin

	/**
	 * @brief Pointers to the beginning of each name in `name_list`.
	 * @note I'm allocating far too much memory here, but it's honestly safer/easier to just allocate it all at once,
	 *			than have it be dynamic, and have to keep `realloc`ing.
	 */
	const char **names = ecalloc(name_list_size, sizeof(char*)); /* [alloc:names] - freed locally */

	// we know that the first name in `name_list` begins at index 0, so we can fill it in immediately
	names[0] = &name_list[0];

	/* ————————————————————————————————————————————————————————————— */

	/// @note `xats->arr` is set to `NULL` initially, but then is allocated by `REALLOC_FOR`,
	///			because of the rule that `realloc(NULL, ...)` will allocate new memory.
	XATList *const xats = ecalloc(1, sizeof(XATList)); /* [alloc:xats,xat-arr] - both freed by `freeXAT` */
	size_t alloc_count = 0;

	/* ————————————————————————————————————————————————————————————— */

	/// The number of bytes of `name_list` that have been parsed.
	ssize_t len_parsed = 0;

	while (len_parsed < name_list_size) {
		// find the next nullbyte
		const size_t name_len = strlen(name_list + len_parsed);
		if (name_len == 0) break;

		len_parsed += name_len + 1; // +1 to skip over the nullbyte

		// since we now know the length of this name,
		//	we're marking where the beginning of the *next* name is
		// (+1 to mark the location of the *next* name)
		names[xats->count + 1] = name_list + len_parsed;

		/* ——————————————————————————————————————————————————————————————— */

		const char *const name = names[xats->count];

		// the length of the name that we'll use to test against known name values
		//	(i.e. the length of the name without flags)
		size_t test_name_len = name_len;

		// find the `#` in the name - if it exists, then anything after it is an xattr flag
		const xat_flag_t *xat_flags = strchr(name, '#');
		if (xat_flags != NULL) {
			test_name_len = (size_t)(xat_flags - name);
			xat_flags++; // move to the character after the `#`
		}

		/* ——————————————————————————————————————————————————————————————— */

		const ssize_t value_len = getxattr(path, name, NULL, 0, 0, XAT_OPTIONS);
		char *const value = emalloc(value_len);

		const ssize_t new_value_len = getxattr(path, name, value, value_len, 0, XAT_OPTIONS);

		if (new_value_len != value_len) {
			// I rly don't know if this would ever happen, but this check is here anyways, as a contingency
			debug(WARNING, "values for '%s' were different sizes between runs of `listxattr`", path);
		}
		assert(new_value_len == value_len);

		/* ——————————————————————————————————————————————————————————————— */

		XattrType type = XT_COUNT;

		/// The visual width of the formatted value string, unless
		///		the formatted string contains an embedded newline, in which case `valwidth == (size_t)-1`.
		size_t valwidth = 0;

		// technically the memory was allocated by one of the function's called by `parse_value`,
		//	but it's easier to summarise it like this
		/* [alloc:xat-value] - freed by `freeXAT` */
		StringBuilder sb_value = parse_value(&type, &valwidth, name, value, test_name_len, value_len);
		efree(value);

		// if the formatted value contains a newline, then prepend a newline to the value string
		// if (sb_value != NULL && valwidth == VAL_CONTAINS_NL) sb_prechr(sb_value, '\n');

		/* ——————————————————————————————————————————————————————————————— */

		// make sure we've allocated enough memory to add the new `XATInfo` object
		REALLOC_FOR(xats->arr, xats->count, alloc_count);

		xats->arr[xats->count++] = (XATInfo){
			.type = type,

			// now allocate memory for the individual `name`
			//	note: `memcpy(emalloc(...), ...)` is essentially `strdup`, except we already know the length
			.name = memcpy(emalloc(name_len + 1), name, name_len + 1), /* [alloc:xat-name] - freed by `freeXAT` */
			.value = sb_strdup(sb_value),

			.namelen = name_len,
			.width = valwidth
		};
	}

	/* ——————————————————————————————————————————————————————————————— */

	efree(name_list); /* [free:name_list] - allocated locally */
	efree(names);	  /* [free:names]	  - allocated locally */

	return xats;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline void freeXAT(const XATList *const xats) {
	if (xats == &XAT_DUMMY__ || xats == NULL) return;

	for (size_t i = 0; i < xats->count; i++) {
		const XATInfo *const xat = &xats->arr[i];
		efree(xat->name	); /* [free:xat-name ] - allocated in `checkXattr` */
		efree(xat->value); /* [free:xat-value] - allocated in `checkXattr` by `parse_value` */
	}

	/* [free:xats,xat-arr] - both allocated in `checkXattr` */
	efree(xats->arr);
	efree(xats);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#undef EOL

#define fnwrite(ptr, nitems) \
	fwrite((ptr), sizeof((ptr)[0]), (nitems), stdout)

/* ——————————————————————————————————————————————————————————————— */

static inline void print_nl(const lines_t lines, const uint8_t depth, const bool is_last) {
	colprint(RESET_ALL); putchar('\n');
	print_empty_tree(lines, depth + 1, is_last, NO_PRINT_BRANCH);
	putspaces(XAT_INDENT_COUNT);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline void print_plist_data(
	const char *data, const char *const SOL, const char *const EOL,
	const size_t tree_width, const lines_t lines, const uint8_t depth, const bool is_last
) {
	// unpack the indentation level, which was stored in the character after `PL_DATA_BEGIN_CHR`
	const size_t indent = (size_t)(data[1]);

	// move the data pointer past `PL_DATA_BEGIN_CHR` and the indentation char
	data += 2;

	// the number of characters used on this line up to this point (+ the right padding of the data)
	const size_t line_len = tree_width + XAT_INDENT_COUNT + (indent * PLIST_TABSIZE()) + PL_DATA_RPAD;

	/* —————————————————————————————————— */

	// how many bytes in the `data` string need to be printed
	const size_t data_bytes = EOL - data;
	const char *const data_end = data + data_bytes;

	const size_t term_width = gettermwidth();

	// the visual width available in which to print bytes
	const size_t data_len = (
		term_width == 0							? PL_DATA_DEFAULT_LEN :
		term_width < line_len + PL_DATA_MINLEN	? PL_DATA_MINLEN :
		term_width - line_len
	);

	/* —————————————————————————————————— */

	const size_t lines_to_print = data_bytes / data_len;

	for (size_t lines_printed = 0; lines_printed <= lines_to_print; lines_printed++) {
		const char *const data_line_beg = data + (lines_printed * data_len);

		const size_t bytes_left = data_end - data_line_beg;
		const bool is_last_line = bytes_left < data_len;

		const size_t bytes_to_print = is_last_line ? bytes_left : data_len;

		print_nl(lines, depth, is_last);

		// print from the beginning of the line to the beginning of the data
		//	this is the plist's indentation (including indent guides, etc.)
		fnwrite(SOL, data - SOL - 2);
		fnwrite(data_line_beg, bytes_to_print);
	}
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void print_xattr(const FileStat *const pFS, const lines_t lines, const uint8_t depth) {
	if (!LIST_XATS() || pFS->xat == NULL) return;

	const bool has_children = pFS->f != NULL && pFS->f->child_count != 0;
	const XATList *const xats = pFS->xat;

	/* ——————————————————————————————————————————————————————————————— */

	for (size_t i = 0; i < xats->count; i++) {
		const XATInfo *const xat = &xats->arr[i];
		const bool is_last = i == xats->count - 1 && !has_children;

		/* ——————————————————————————————————————————————————————————————— */

		colprint(RESET_ALL);
		putchar('\n');

		size_t tree_width = 0;
		print_empty_tree_addlen(lines, depth + 1, is_last, PRINT_BRANCH, &tree_width);

		/* ——————————————————————————————————————————————————————————————— */

		size_t line_len = tree_width + STRLEN(" ") + xat->namelen + STRLEN(": ");
		const size_t term_width = gettermwidth();

		// print an initial newline if the formatted value string contains a newline,
		//	or if the string will overflow the screen
		const bool do_newline = (
			xat->width == VAL_CONTAINS_NL || (
				line_len + xat->width > term_width
				&& term_width != 0
			)
		);

		colprint(XAT_NAME_COL);
		putchar(' ');

		const char *const flags = memchr(xat->name, '#', xat->namelen);
		const size_t pure_name_len = flags ? flags - xat->name : xat->namelen;

		fnwrite(xat->name, pure_name_len);

		if (flags != NULL) {
			colprint(PUNCT);
			printf("#%s%s", getcol(XAT_FLAG_COL), flags + 1);
		}

		printf("%s:%s", getcol(PUNCT), do_newline ? "" : " ");

		/* ——————————————————————————————————————————————————————————————— */

		/// @todo if `xat->value == NULL`, print an error message instead
		if (xat->value == NULL) continue;

		/* ——————————————————————————————————————————————————————————————— */

		const char *const value = xat->value + (xat->value[0] == '\n');

		/// @note The only purpose of `"dummy string"` is so that `EOL[0] != '\0'` on the first iteration.
		const char *EOL = "dummy string";
		const char *SOL = value;
		const char *data;

		while (*EOL != '\0') {
			EOL = strchrnul(SOL, '\n');

			if (xat->type == XT_PLIST && ( data = memchr(SOL, PL_DATA_BEGIN_CHR, EOL - SOL) )) {
				print_plist_data(data, SOL, EOL, tree_width, lines, depth, is_last);

			} else {
				if (do_newline) print_nl(lines, depth, is_last);
				fnwrite(SOL, EOL - SOL);
			}

			SOL = EOL + STRLEN("\n");
		}

		#ifdef DEBUG_XAT_LENS
		if (!do_newline) printf("\n%*s│", (int)(line_len + xat->width - 1), "");
		#endif
	}

	/* ——————————————————————————————————————————————————————————————— */

	freeXAT(xats);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
