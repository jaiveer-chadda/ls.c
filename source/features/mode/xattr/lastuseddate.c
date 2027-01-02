/// @file features/mode/xattr/lastuseddate.c

#include <stdio.h>
#include <string.h>

#include "malloc.h"
#include "debugging.h"
#include "strbuilder.h"
#include "options/options.h"
#include "features/features.h"

/* —— Definitions —————————————————————————————————————————————————————————————————————————————————————————————————— */

#define ISO_8601E_MAXLEN	STRLEN("yyyy-mm-ddTHH:MM:SS.nnnnnnnnn+zzzz")

#define MINIFIED_MAXLEN		STRLEN("yyyymmddHHMMSS+zzzz")
#define MINIFIED_FORMAT		"%Y%m%d%H%M%S%z"

/* ——————————————————————————————————————————————————————————————— */

#define IS_TZ_UTC(tz) ((bool)( \
	(tz)[0] == '+' && \
	(tz)[1] == '0' && (tz)[2] == '0' &&	\
	(tz)[3] == '0' && (tz)[4] == '0'	\
))

/* —— —— parse_lastuseddate() —— ————————————————————————————————————————————————————————————————————————————————— *///

/**
 * @brief Format raw `com.apple.lastuseddate` data into the ISO-8601-Extended time format.
 *
 * @param data[in] The raw, 16-byte data continaing the time information.
 * @return `const char*` – A heap-allocated string in the ISO-8601-Extended time format.
 *							either:
 *								`yyyy-mm-dd HH:MM:SS.nnnnnnnnn+zzzz or
 *								`yyyy-mm-dd HH:MM:SS.nnnnnnnnnZ`
 */
StringBuilder parse_lastuseddate(size_t *const width, const char *const data) {

	/* —— get raw secs / nsec ———————————————————————————————————————— */

	// read the data 8 bytes at a time, so we can capture the epoch and nanosecond times in a single read,
	//	rather than having to read them as single bytes and add them up afterwards
	// this also saves us from having to convert from big to little endian, since macos' data is all little endian
	const uint64_t
		secs = ((uint64_t*)data)[0],
		nsec = ((uint64_t*)data)[1];

	// make sure that none of the values are going to overflow
	static_assert(sizeof(time_t) >= sizeof(long));
	assert(secs <= (uint64_t)LONG_MAX);
	assert(nsec <= (uint64_t)LONG_MAX);

	/* —— convert to tm & run strftime ——————————————————————————————— */

	// convert the raw epoch time into a `struct tm` object
	const struct tm *const time_tm = localtime((time_t*)&secs);
	if (time_tm == NULL) return NULL;

	// +1 for the nullbyte
	char timebuf[MINIFIED_MAXLEN + 1] = {0};

	// get the time - including the timezone, but excluding nsec
	const size_t timelen = strftime(timebuf, sizeof(timebuf), MINIFIED_FORMAT, time_tm);

	if (timelen == 0 || timebuf[0] == '\0') {
		efree(timebuf);
		return NULL;
	}

	/* —— split time into segments ——————————————————————————————————— */

	// `timebuf` currently looks like:
	// `yyyymmddHHMMSS±zzzz`
	// or
	// `yyyymmddHHMMSSZ`

	assert(timelen == STRLEN("yyyymmddHHMMSS+zzzz")
		|| timelen == STRLEN("yyyymmddHHMMSSZ")
	);

	const char
		*const p_yr = timebuf + STRLEN( "" ),
		*const p_mo = timebuf + STRLEN("yyyy"),
		*const p_dy = timebuf + STRLEN("yyyymm"),
		*const p_hr = timebuf + STRLEN("yyyymmdd"),
		*const p_mi = timebuf + STRLEN("yyyymmddHH"),
		*const p_sc = timebuf + STRLEN("yyyymmddHHMM"),
		*const p_tz = timebuf + STRLEN("yyyymmddHHMMSS");
	//
	/* —— colour setup ——————————————————————————————————————————————— */

	setActive(RESET_ALL);

	const char *const punc_ansi = getcol(LIGHT_PUNCT);
	const char *const numb_ansi = getcol(TIMEDIG_COL);

	/* —— create str w/o TZ —————————————————————————————————————————— */

	StringBuilder sb = sb_init(ISO_8601E_MAXLEN);
	*width = 0;

	sb_printf(sb,							"%2$s"
			"%04$.*05$s"	"%1$s"	"-"		"%2$s"
			"%06$.*07$s"	"%1$s"	"-"		"%2$s"
			"%08$.*09$s"	"%1$s"	"%3$C"	"%2$s"
			"%10$.*11$s"	"%1$s"	":"		"%2$s"
			"%12$.*13$s"	"%1$s"	":"		"%2$s"
			"%14$.*15$s"	"%1$s"	"."		"%2$s"
			"%16$0*17$llu",

		punc_ansi, numb_ansi, ISO_8601E_SEPCHR,

		p_yr, (int)STRLEN("yyyy"),
		p_mo, (int)STRLEN("mm"  ),
		p_dy, (int)STRLEN("dd"  ),
		p_hr, (int)STRLEN("HH"  ),
		p_mi, (int)STRLEN("MM"  ),
		p_sc, (int)STRLEN("SS"  ),
		nsec, (int)STRLEN("nnnnnnnnn")
	);

	*width += STRLEN("yyyy-mm-ddTHH:MM:SS.nnnnnnnnn");

	/* —— add TZ to str —————————————————————————————————————————————— */

	// if the timezone is in the form `±HHMM` (and != `+00:00`)
	if ((p_tz[0] == '+' || p_tz[0] == '-') && !IS_TZ_UTC(p_tz)) {
		assert(p_tz[1] != '\0', "the timezone should never have been _just_ `+`/`-`");

		sb_addcol(sb, LIGHT_PUNCT); sb_addchr(sb, p_tz[0]); // +/-
		sb_addcol(sb, TIMEDIG_COL); sb_addstr(sb, p_tz + STRLEN("+"), 2);
		sb_addcol(sb, LIGHT_PUNCT); sb_addchr(sb, ':');
		sb_addcol(sb, TIMEDIG_COL); sb_addstr(sb, p_tz + STRLEN("+zz"), 2);
		*width += STRLEN("+zz:zz");

		assert(p_tz[STRLEN("+zzzz")] == '\0', "there shouldn't be any characters after `±HHMM`");

	} else {
		assert((p_tz[0] == 'Z' && p_tz[1] == '\0') || IS_TZ_UTC(p_tz),
			"the timezone should either be just the letter `Z`, or it should be `+0000`"
		);

		sb_addcol(sb, LIGHT_PUNCT);
		sb_addchr(sb, 'Z');
		(*width)++;
	}

	/* —— cleanup & return ——————————————————————————————————————————— */

	// the string held by `sb` should now look like:
	// `yyyy-mm-ddTHH:MM:SS.nnnnnnnnn±zz:zz`
	// i.e.
	//	`2026-06-25T18:19:37.398944974±04:00`
	//	 or
	//	`2026-06-25T14:19:37.398944974Z`
	return sb;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
