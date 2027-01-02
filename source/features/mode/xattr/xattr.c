/// @file features/mode/xattr/xattr.c

#include <stdio.h>
#include <string.h>
#include <sys/xattr.h>

#include "_xattr.h"
#include "malloc.h"
#include "strings.h"
#include "debugging.h"
#include "output/output.h"
#include "options/options.h"

static const XATList XAT_DUMMY__ = {0};

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#ifndef DEBUG_MODE
XATList *checkXattr(const path_t path) {
	const ssize_t list_size = listxattr(path, NULL, 0, XATTR_NOFOLLOW);
	return (XATList*)(list_size > 0 ? &XAT_DUMMY__ : NULL);
}
#else

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline const char *parse_value(
	const char *const name, const char *const value,
	const size_t name_len , const size_t value_len
) {
	// if the value begins with `bplist00`, it should be formatted as a plist
	if (strncmp(value, "bplist00", STRLEN("bplist00")) == 0)
		return parse_bplist(value, value_len);

	// if the name (without any flags) is `com.apple.lastuseddate`, then use its custom formatter
	if (strncmp(name, "com.apple.lastuseddate", name_len) == 0 && (value_len == LASTUSEDDATE_DATA_LEN))
		return parse_lastuseddate(value);

	// use `macl`'s custom formatter (array of [flags & uuid])
	if (strncmp(name, "com.apple.macl", name_len) == 0 && (value_len % MACL_DATA_LEN == 0))
		return parse_macl(value, value_len);

	// if the value is valid utf-8, then print it as a regular string
	if (is_valid_utf8(value, value_len))
		return parse_utf8_escaped(value, value_len);

	// if nothing else matches, print the value as an array of bytes, capped at `BYTE_ARRAY_MAXLEN`
	return parse_byte_array(value, value_len);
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
		debug(WARNING, "xattr lists for '%s' were different sizes between runs of `listxattr`");
		if (new_list_size <= 0) { efree(name_list); return NULL; }
	}

	/* ——————————————————————————————————————————————————————————————— */

	// the names we get in `name_list` are formatted as:
	//	"name1␀name2␀name3␀"
	//		  ^		^	  ^	 (note the nullbytes)
	// so we have to iterate through the `name_list` string to figure out where each of the names begin

	/// Pointers to the beginning of each name in `name_list`.
	/// @note I'm allocating far too much memory here, but it's honestly safer/easier to just allocate it all at once,
	///			than have it be dynamic, and have to keep `realloc`ing.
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
		assert(new_value_len == value_len);

		if (xat_flags != NULL) { /** @todo implement parsing of `xat_flags` */ }

		/* ——————————————————————————————————————————————————————————————— */

		// technically the memory was allocated byone of the function's called by `parse_value`,
		//	but it's easier to summarise it like this
		/* [alloc:xat-value] - freed by `freeXAT` */
		const char *const val_string = parse_value(name, value, test_name_len, value_len);
		efree(value);

		/* ——————————————————————————————————————————————————————————————— */

		// make sure we've allocated enough memory to add the new `XATInfo` object
		REALLOC_FOR(xats->arr, xats->count, alloc_count);

		xats->arr[xats->count++] = (XATInfo){
			// now allocate memory for the individual `name`
			//	note: `memcpy(emalloc(...), ...)` is essentially `strdup`, except we already know the length
			.name = memcpy(emalloc(name_len + 1), name, name_len + 1), /* [alloc:xat-name] - freed by `freeXAT` */
			.value = val_string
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

#undef EOL

void print_xattr(const FileStat *const pFS, const lines_t lines, const uint8_t depth) {
	if (!LIST_XATS() || pFS->xat == NULL) return;

	const bool has_children = pFS->f != NULL && pFS->f->child_count != 0;
	const XATList *const xats = pFS->xat;

	for (size_t i = 0; i < xats->count; i++) {
		const XATInfo *const xat = &xats->arr[i];
		const bool is_last = i == xats->count - 1 && !has_children;

		colprint(RESET_ALL);
		putchar('\n');

		print_empty_tree(lines, depth + 1, is_last, PRINT_BRANCH);

		colprint(toColour( .fg = 147 ));
		printf(" %s%s: ", xat->name, getcol(PUNCT));

		const char *SOL = xat->value;
		const char *EOL = "dummy string";

		while (*EOL != '\0') {
			EOL = strchrnul(SOL, '\n');

			colprint(RESET_ALL); putchar('\n');
			print_empty_tree(lines, depth + 1, is_last, NO_PRINT_BRANCH);
			putspaces(4);

			printf("%.*s", (int)(EOL - SOL), SOL);

			SOL = EOL + STRLEN("\n");
		}
	}

	freeXAT(xats);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !DEBUG_MODE */
