/// @file features/mode/xattr.c

#include <stdio.h>
#include <string.h>
#include <sys/xattr.h>
#include <CoreFoundation/CoreFoundation.h>
#undef assert // CoreFoundation includes `<assert.h>` for some reason
#undef static_assert

#include "malloc.h"
#include "debugging.h"
#include "strbuilder.h"
#include "features/features.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#ifndef DEBUG_MODE
bool checkXattr(const path_t path) {
	return listxattr(path, NULL, 0, XATTR_NOFOLLOW) > 0;
}
#else

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline const char *parse_bplist(const char *const data, const size_t len) {

	const CFDataRef input_data = CFDataCreate(NULL, (unsigned char*)data, (CFIndex)len);
	// I don't know why we're comparing a struct to `NULL`, but that's what was explicitly stated in the docs
	if (input_data == NULL) return NULL;

	/* ——————————————————————————————————————————————————————————————— */

	const CFPropertyListRef raw_plist = CFPropertyListCreateWithData(
		NULL, input_data, kCFPropertyListImmutable, NULL, NULL
	);

	if (raw_plist == NULL) {
		CFRelease(input_data);
		return NULL;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const CFDataRef xml_cf = CFPropertyListCreateData(NULL, raw_plist, kCFPropertyListXMLFormat_v1_0, 0, NULL);

	if (xml_cf == NULL) {
		CFRelease(raw_plist);
		CFRelease(input_data);

		return NULL;
	}

	/* ——————————————————————————————————————————————————————————————— */

	const char *const unformatted_xml = (char*)CFDataGetBytePtr(xml_cf); /** Unformatted XML String. */
	size_t xml_len = CFDataGetLength(xml_cf);

	/* ——————————————————————————————————————————————————————————————— */

	// now we need to remove the header from the unformatted xml string
	// the header looks something like:
	//		<?xml version="1.0" encoding="UTF-8"?>
	//		<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
	//		<plist version=...

	// I have to use `strnstr` here, since `unformatted_xml` isn't null-terminated,
	//	and so I can't have the search go beyond the end of the string
	const char *formatted_xml = strnstr(unformatted_xml, "<plist ", xml_len);

	// if we found `<plist`, then move the start of the string to that point,
	if (formatted_xml != NULL) {
		// and adjust the length accordingly
		xml_len -= formatted_xml - unformatted_xml;
	} else { // otherwise, just continue using the original, unformatted string
		formatted_xml = unformatted_xml;
	}

	// strip the trailing newline from `formatted_xml`, if it exists
	if (formatted_xml[xml_len - 1] == '\n') xml_len--;

	// allocate memory for the formatted string - +1 for the null terminator
	char *const output_str = memcpy(emalloc(xml_len + 1), formatted_xml, xml_len);
	// null-terminate `output_str`
	output_str[xml_len] = '\0';

	/* ——————————————————————————————————————————————————————————————— */

	CFRelease(xml_cf);

	// the string shouldn't be edited from now on, so we can set it to `const`
	return (const char *)output_str;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define LASTUSEDDATE_DATA_LEN 16

#define TZ_LEN STRLEN("+ZZZZ")
#define NS_LEN STRLEN(".nnnnnnnnn")

#define ISO_8601E_MAXLEN STRLEN("yyyy-mm-dd HH:MM:SS.nnnnnnnnn+ZZZZ")
// not exactly ISO 8601, but I prefer it w a space
#define ISO_8601E_FORMAT "%Y-%m-%d %H:%M:%S%z"

static inline const char *parse_lastuseddate(const char *const data) {

	// read the data 8 bytes at a time, so we can capture the epoch and nanosecond times in a single read,
	//	rather than having to read them as single bytes and add them up afterwards
	// this also saves us from having to convert from big to little endian, since macos' data is all little endian
	const uint64_t
		epoch_time	= ((uint64_t*)data)[0],
		nanoseconds	= ((uint64_t*)data)[1];

	// make sure that none of the values are going to overflow
	static_assert(sizeof(time_t) >= sizeof(long));
	assert(epoch_time  <= (uint64_t)LONG_MAX);
	assert(nanoseconds <= (uint64_t)LONG_MAX);

	/* ——————————————————————————————————————————————————————————————— */

	// convert the raw epoch time into a `struct tm` object
	const struct tm *const time_tm = localtime((time_t*)&epoch_time);
	if (time_tm == NULL) return NULL;

	// +1 for the nullbyte
	char *const time_buf = emalloc(ISO_8601E_MAXLEN + 1);

	// get the time - including the timezone, but excluding nanoseconds
	const size_t base_time_len = strftime(time_buf, ISO_8601E_MAXLEN + 1, ISO_8601E_FORMAT, time_tm);

	if (base_time_len == 0 || time_buf[0] == '\0') {
		efree(time_buf);
		return NULL;
	}

	/* ——————————————————————————————————————————————————————————————— */

	// the buffer currently looks like:
	// `2026-06-25T18:19:37+0400`

	// mark where the timezone begins
	char *const tz_begin = time_buf + base_time_len - (TZ_LEN + 1);

	// move the timezone over by `NS_LEN` (10) spaces, so the buffer looks like:
	// `2026-06-25T18:19:37··········+0400` (where · is an undefined byte)
	memmove(tz_begin + NS_LEN, tz_begin, TZ_LEN + 1);

	// allocate enough space for the nanosecond string on the stack (+1 for the nullbyte, which `snprintf` needs)
	//	we can't write into `time_buf` directly, since `snprintf` insists on adding a nullbyte,
	//	so we'd be overwriting the timezone data if we did
	char nsec_buf[NS_LEN + 1] = {0};

	// into that buffer, write the formatted nanoseconds string (and a `.`)
	//	note that we're padding the nanoseconds with 0s on the left, cos we want `123456` to turn into `000123456`
	snprintf(nsec_buf, sizeof(nsec_buf), ".%0*llu", (int)(NS_LEN - 1), nanoseconds);

	// copy the nanoseconds into the space we left using `memmove`
	memcpy(tz_begin + 1, nsec_buf, NS_LEN);

	// finally, null-terminate the string
	time_buf[ISO_8601E_MAXLEN] = '\0';

	/* ——————————————————————————————————————————————————————————————— */

	// the buffer should now look like:
	// `2026-06-25T18:19:37.398944974+0400`
	return time_buf;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/// Whether a given index is an index at which a UUID has a separator.
#define IS_UUID_SEP(idx) \
	((idx) == 4 || (idx) == 6 || (idx) == 8 || (idx) == 10)

/* ——————————————————————————————————————————————————————————————— */

#define FLAG_DATA_LEN	2
#define UUID_DATA_LEN	16
#define MACL_DATA_LEN	(UUID_DATA_LEN + FLAG_DATA_LEN)

/* ——————————————————————————————————————————————————————————————— */

#define FLAG_SEP_STR	";"
#define UUID_SEP_CHR	'-'

#define FLAG_STR_LEN	(STRLEN("00C1") + STRLEN(FLAG_SEP_STR))
#define UUID_STR_LEN	(STRLEN("4E036806-9DE8-4926-ABA1-8B677D68F684"))
#define MACL_STR_LEN	(FLAG_STR_LEN + UUID_STR_LEN)

#define MACL_BEG_STR	"<["
#define MACL_END_STR	"]>"
#define MACL_SEP_STR	",\n  " // this string's trailing spaces should be equal to `len(MACL_BEG_STR)`

/* ——————————————————————————————————————————————————————————————— */

static inline const char *parse_macl(const char *const data, const size_t len) {
	assert(len % MACL_DATA_LEN == 0);
	const size_t chunk_count = len / MACL_DATA_LEN;

	// initially allocate enough memory for at least one entry
	StringBuilder sb = sb_init(STRLEN(MACL_BEG_STR) + MACL_STR_LEN + STRLEN(MACL_END_STR));
	bool is_first = true;

	/* ——————————————————————————————————————————————————————————————— */

	sb_addstr(sb, MACL_BEG_STR, STRLEN(MACL_BEG_STR));

	for (size_t chunk = 0; chunk < chunk_count; chunk++) {
		const uint8_t *const chk_data = (const uint8_t*)(&data[chunk * MACL_DATA_LEN]);

		// ignore chunks whose flags == 0
		if (chk_data[0] == 0x00 && chk_data[1] == 0x00) continue;

		/* ——————————————————————————————————————————————————————————————— */

		// add the separator string before every entry except the first
		if (!is_first) sb_addstr(sb, MACL_SEP_STR, STRLEN(MACL_SEP_STR));
		is_first = false;

		// add the two flag bytes, preserving their original order
		char flag_str[FLAG_STR_LEN + 1] = {0};
		snprintf(flag_str, sizeof(flag_str), "%02hhX%02hhX%s", chk_data[0], chk_data[1], FLAG_SEP_STR);
		sb_addstr(sb, flag_str, sizeof(flag_str) - 1);

		/* ——————————————————————————————————————————————————————————————— */

		// format the 16 UUID bytes in standard UUID notation
		for (size_t i = 0; i < UUID_DATA_LEN; i++) {
			if (IS_UUID_SEP(i)) sb_addchr(sb, UUID_SEP_CHR);

			char hex_dig[2 + 1] = {0};
			snprintf(hex_dig, sizeof(hex_dig), "%02hhX", chk_data[i + 2]);
			sb_addstr(sb, hex_dig, sizeof(hex_dig) - 1);
		}
	}

	sb_addstr(sb, MACL_END_STR, STRLEN(MACL_END_STR));

	/* ——————————————————————————————————————————————————————————————— */

	return sb_strdup(sb);
}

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

// spell:ignore macl
