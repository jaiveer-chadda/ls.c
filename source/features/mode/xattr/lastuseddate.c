/// @file features/mode/xattr/lastuseddate.c

#include <stdio.h>
#include <string.h>

#include "malloc.h"
#include "debugging.h"
#include "features/features.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define TZ_LEN STRLEN("+ZZZZ")
#define NS_LEN STRLEN(".nnnnnnnnn")

#define ISO_8601E_MAXLEN STRLEN("yyyy-mm-dd HH:MM:SS.nnnnnnnnn+ZZZZ")
// not exactly ISO 8601, but I prefer it w a space
#define ISO_8601E_FORMAT "%Y-%m-%d %H:%M:%S%z"

/* ——————————————————————————————————————————————————————————————— */

const char *parse_lastuseddate(const char *const data) {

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
