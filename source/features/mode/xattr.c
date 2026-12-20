/// @file features/mode/xattr.c

#include <stdio.h>
#include <string.h>
#include <sys/xattr.h>

#include "malloc.h"
#include "debugging.h"
#include "features/features.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#ifndef DEBUG_MODE

// @
bool checkXattr(const path_t path) {
	return listxattr(path, NULL, 0, XATTR_NOFOLLOW | XATTR_NOFOLLOW_ANY) > 0;
}

#else

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/// @todo implement these as proper options
/*TEMP*/ #define LIST_XATTRS() true
/*TEMP*/ #define XAT_DO_COMP() false

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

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

	// the names we get in `name_list` are formatted as so:
	//	"name1␀name2␀name3␀"
	//		  ^		^	  ^	 (note the nullbytes)
	// so we have to iterate through the `name_list` string to figure out where each of the names begin

	/*TEMP*/ const char *names[32] = { name_list, NULL, /* ... */ }; /** @todo implement dynamic allocation */

	ssize_t names_parsed = 0; /** The number of xattr names that have been parsed so far. */
	ssize_t len_parsed	 = 0; /** The number of bytes of `name_list` that have been parsed. */

	/*DBUG*/ dline();
	/*DBUG*/ debug(DEBUG, "%s", path);

	while (len_parsed < name_list_size) {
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

		const ssize_t value_size = getxattr(path, names[names_parsed], NULL, 0, 0, XAT_OPTIONS);
		char *const value = emalloc(value_size);

		const ssize_t new_value_size = getxattr(path, names[names_parsed], value, value_size, 0, XAT_OPTIONS);
		assert(new_value_size == value_size);

		/*DBUG*/ printf("%s:", names[names_parsed]);

		/*DBUG*/ if (value_size > 4096) {
		/*DBUG*/	puts(" \33[30;41m<too long>\33[m\n");
		/*DBUG*/	efree(value);
		/*DBUG*/	continue;
		/*DBUG*/ }

		/*DBUG*/ for (ssize_t i = 0; i < value_size; i++) printf(" %02hhX", value[i]);
		/*DBUG*/ putchar('\n');
		/*DBUG*/ seestr(value, value_size);
		/*DBUG*/ putchar('\n');

		/*TEMP*/ efree(value);

		/* ——————————————————————————————————————————————————————————————— */

		names_parsed++;
	}

	/* ——————————————————————————————————————————————————————————————— */

	/*DBUG*/ debug(DEBUG, "%-24s %s", path, name_list);
	/*TEMP*/ efree(name_list);
	return true;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !DEBUG_MODE */
