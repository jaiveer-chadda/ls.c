/// @file features/mode/xattr/xattr.c

#include <stdio.h>
#include <string.h>
#include <sys/xattr.h>

#include "_xattr.h"
#include "malloc.h"
#include "strings.h"
#include "debugging.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#ifndef DEBUG_MODE
bool checkXattr(const path_t path) {
	return listxattr(path, NULL, 0, XATTR_NOFOLLOW) > 0;
}
#else

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/// @todo implement these as proper options
/*TEMP*/ #define LIST_XATTRS() true
/*TEMP*/ #define XAT_DO_COMP() false

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/// @todo look into `ATTR_DIR_DATALENGTH` under `DIRECTORY ATTRIBUTES` in `getattrlist(2)`
///			I think it's the info about the recursive size of a directory

/* ——————————————————————————————————————————————————————————————— */

// @
bool checkXattr(const path_t path) {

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
	if (!LIST_XATTRS() || name_list_size <= 0) return name_list_size > 0;

	/* ——————————————————————————————————————————————————————————————— */

	char *const name_list = emalloc(name_list_size);
	const ssize_t new_list_size = listxattr(path, name_list, name_list_size, XAT_OPTIONS);

	if (new_list_size != name_list_size) {
		// I rly don't know if this would ever happen, but this check is here as a contingency
		debug(WARNING, "xattr lists for '%s' were different sizes between runs of `listxattr`");
		if (new_list_size <= 0) { efree(name_list); return false; }
	}

	/* ——————————————————————————————————————————————————————————————— */

	// the names we get in `name_list` are formatted as:
	//	"name1␀name2␀name3␀"
	//		  ^		^	  ^	 (note the nullbytes)
	// so we have to iterate through the `name_list` string to figure out where each of the names begin

	/*TEMP*/ const char *names[32] = { name_list, NULL, /* ... */ }; /** @todo implement dynamic allocation */

	ssize_t names_parsed = 0; /** The number of xattr names that have been parsed so far. */
	ssize_t len_parsed	 = 0; /** The number of bytes of `name_list` that have been parsed. */

	/*DBUG*/ debug(DEBUG, "%s", path);

	while (len_parsed < name_list_size) {
		// find the next nullbyte
		const size_t name_len = strlen(name_list + len_parsed);

		if (name_len == 0) {
			/*TEMP*/ debug(WARNING, "xattr name len = 0");
			break;
		}

		len_parsed += name_len + 1; // +1 to skip over the nullbyte

		// since we now know the length of this name,
		//	we're marking where the beginning of the next name is
		// (+1 to mark the location of the _next_ name)
		names[names_parsed + 1] = name_list + len_parsed;

		/* ——————————————————————————————————————————————————————————————— */

		const char *const name = names[names_parsed];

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

		const ssize_t value_size = getxattr(path, name, NULL, 0, 0, XAT_OPTIONS);
		char *const value = emalloc(value_size);

		const ssize_t new_value_size = getxattr(path, name, value, value_size, 0, XAT_OPTIONS);
		assert(new_value_size == value_size);

		if (xat_flags != NULL) { /** @todo implement parsing of `xat_flags` */ }

		/*DBUG*/ printf("%s: ", name);

		/*DBUG*/ if (value_size > 4096) {
		/*DBUG*/	puts(" \33[30;41m<too long>\33[m\n");
		/*DBUG*/	efree(value);
		/*DBUG*/	continue;
		/*DBUG*/ }

		// if the value begins with `bplist00`, it should be formatted as a plist
		if (strncmp(value, "bplist00", STRLEN("bplist00")) == 0) {
			/*DBUG*/ putchar('\n');
			const char *const plist_str = parse_bplist(value, value_size);
			/*DBUG*/ printf("\33[32m%s\33[m\n", plist_str);
			/*TEMP*/ efree(plist_str);

		// if the name (without any flags) is `com.apple.lastuseddate`, then use its custom formatter
		} else if (strncmp(name, "com.apple.lastuseddate", test_name_len) == 0) {
			/*TEMP*/ if (value_size != LASTUSEDDATE_DATA_LEN) debug(ERROR, "lastuseddate size != 16");
			const char *const time_str = parse_lastuseddate(value);
			/*DBUG*/ printf("\33[32m%s\33[m\n", time_str);
			/*TEMP*/ efree(time_str);

		} else if (strncmp(name, "com.apple.macl", test_name_len) == 0) {
			/*TEMP*/ if (value_size % MACL_DATA_LEN != 0) debug(ERROR, "macl size %% 18 != 0");
			const char *const macl_str = parse_macl(value, value_size);
			/*DBUG*/ if (macl_str != NULL) printf("\n\33[32m%s\33[m\n", macl_str);
			/*TEMP*/ efree(macl_str);
		} else {
			const bool is_utf8 = is_valid_utf8(value, value_size);

			if (is_utf8) {
				// print escaped string
			} else if (value_size <= 16) {
				// print byte array
			} else {
				// print length
			}

			// /*DBUG*/ for (ssize_t i = 0; i < value_size; i++) printf(" %02hhX", value[i]);
			// /*DBUG*/ putchar('\n');
			/*DBUG*/ seestr(value, value_size);
		}

		/* ——————————————————————————————————————————————————————————————— */

		/*DBUG*/ putchar('\n');
		/*TEMP*/ efree(value);

		names_parsed++;
	}

	/* ——————————————————————————————————————————————————————————————— */

	// /*DBUG*/ debug(DEBUG, "%-24s %s", path, name_list);
	/*TEMP*/ efree(name_list);
	/*DBUG*/ dline();
	return true;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !DEBUG_MODE */
