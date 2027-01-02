/// @file icons/config/read-config-file.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "malloc.h"
#include "iconfig.h"
#include "debugging.h"
#include "icons/icons.h"
#include "model/global.h"

/* —— Definitions & Constants —————————————————————————————————————————————————————————————————————————————————————— */

#if defined(DEBUG_MODE) && defined(TRACE_ICON_PARSING)
#	define TRACE_ICON_PARSING 1
#	define STRINGIFY_STATE(state) ( \
	(state) == STATE_PARSING_SUCCESS	? "PARSING_SUCCESS" : \
	(state) == STATE_PATTERN_INDENT		? "PATTERN_INDENT " : \
	(state) == STATE_PATTERN_READ		? "PATTERN_READ   " : \
	(state) == STATE_ICON_INDENT		? "ICON_INDENT    " : \
	(state) == STATE_ICON_READ			? "ICON_READ      " : \
	(state) == STATE_LINE_END			? "LINE_END       " : \
	(state) == STATE_INVALID			? "INVALID        " : \
	(state) == STATE_IGNORE				? "IGNORE         " : \
	/**/								  "--- unknown ---"	  \
)
#	define PRINT_BYTE_TRACE() do {						\
	debug(INFO, "'%c' : %hhX "							\
		":: %2zd -> %2zd "								\
		":: %s%5s%15s" "%3s%s",							\
		(ssize_t)chr_to_parse, (ssize_t)chr_to_parse,	\
		bytes_before, b_read,							\
		\
		state_before,									\
		state_before == state_after ? "" : " --> ",		\
		state_before == state_after ? "" : state_after,	\
		\
		error_msg == NULL ? "" : " : ",					\
		error_msg == NULL ? "" : error_msg				\
	);													\
} while (0)
#else
#	define TRACE_ICON_PARSING 0
#endif

#if defined(DEBUG_MODE) && defined(DEBUG_N_ICONS) && DEBUG_N_ICONS != 0
#	define DO_DEBUG_ICONS	true
#else
#	define DO_DEBUG_ICONS	false
#	define DEBUG_N_ICONS	0	/* this is needed so I don't get an "unrecognised token" error for `DEBUG_N_ICONS` */
#endif

/* ——————————————————————————————————————————————————————————————— */

#define BUFSIZE			((size_t)(1 << 12))
#define INIT_DEFS_COUNT	32

#define COMMENT_CHAR	'#'
#define ASSIGNMENT_CHAR	'='

#define CHAR_TO_LOWER(chr) (			\
	(('A' <= (chr)) && ((chr) <= 'Z'))	\
		? ((chr) + ('a' - 'A'))			\
		: (chr)							\
)

/* ——————————————————————————————————————————————————————————————— */

typedef unsigned char uchar_t;
typedef uint32_t uwchar_t;

typedef enum ParsingState {
	STATE_PARSING_SUCCESS,
	STATE_PATTERN_INDENT,
	STATE_PATTERN_READ,
	STATE_ICON_INDENT,
	STATE_ICON_READ,
	STATE_LINE_END,

	STATE_INVALID,
	STATE_IGNORE,
	STATE_INIT = STATE_PATTERN_INDENT,
} ParsingState;

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— parseUTF8Seq() ——————————————————————————————————————————————————————————————————————————————————————————————— */

#define RETURN_ERROR(msg) do { *error_msg = (msg); return -1; } while (0)

/* ——————————————————————————————————————————————————————————————— */

static inline int8_t parseUTF8Seq(uwchar_t *const icon,
	const uchar_t seq[4], const size_t line_chars_left, const char **const error_msg
) {

	if (line_chars_left == 0) RETURN_ERROR("line too long - UTF-8 sequence truncated");

	/* ——————————————————————————————————————————————————————————————— */

	int8_t seq_len = 0;

	if		((seq[0] >> 7) == ((1 << 1) - 2) /* 00000 */) { *icon = seq[0]; return 1; } // short-circuit ASCII chars
	else if	((seq[0] >> 6) == ((1 << 2) - 2) /* 00010 */) RETURN_ERROR("unexpected continuation byte in 1st position");
	else if	((seq[0] >> 5) == ((1 << 3) - 2) /* 00110 */) seq_len = 2;
	else if	((seq[0] >> 4) == ((1 << 4) - 2) /* 01110 */) seq_len = 3;
	else if	((seq[0] >> 3) == ((1 << 5) - 2) /* 11110 */) seq_len = 4;
	else RETURN_ERROR("invalid UTF-8 byte encountered");

	assert(2 <= seq_len && seq_len <= 4);

	// equivalent to: `if (seq[0] == 0b11000000 || seq[0] == 0b11000001)`
	if ((seq[0] >> 1) == 0x60 /* 1100000 */) RETURN_ERROR("2-byte overlong encoding");
	if ((size_t)(seq_len) > line_chars_left) {
		debug(WARNING, "seq is %hhd long, but there are only %zu chars left on the line", seq_len, line_chars_left);
		RETURN_ERROR("line too long - UTF-8 sequence truncated");
	}

	/* ——————————————————————————————————————————————————————————————— */

	// make sure there are enough continuation bytes after the header
	for (int8_t i = 1; i < seq_len; i++) {
		// if `seq[i] != 0b10xxxxxx`
		if (seq[i] >> 6 != 0x02) RETURN_ERROR("invalid UTF-8 continuation byte");
	}

	/* ——————————————————————————————————————————————————————————————— */

	// reject overlong encodings and UTF-16 surrogate codepoints
	if (seq_len == 3) {
		// the sequence `E0 A0 xx` (U+0800) is the smallest possible 3-byte sequence that isn't overlong
		if (seq[0] == 0xE0 && seq[1] <	0xA0) RETURN_ERROR("3-byte overlong encoding");
		if (seq[0] == 0xED && seq[1] >=	0xA0) RETURN_ERROR("UTF-16 surrogate codepoint (U+D800 <= cp <= U+DFFF)");

	// reject overlong encodings and codepoints above U+10FFFF
	} else if (seq_len == 4) {
		// the sequence `F0 90 xx xx` (U+1'0000) is the smallest possible 4-byte sequence that isn't overlong
		if (seq[0] == 0xF0 && seq[1] <	0x90) RETURN_ERROR("4-byte overlong encoding");
		if (seq[0] == 0xF4 && seq[1] >=	0x90) RETURN_ERROR("UTF-8 codepoint too large (cp > U+10FFFF)");
	}

	/* ——————————————————————————————————————————————————————————————— */

	/*	*/ const uwchar_t head_byte_mask = (1 << (7 - seq_len)) - 1;
	static const uwchar_t cont_byte_mask = (1 << (7 - 1		 )) - 1; /* = `0x3F` = `0b00111111` */

	// this line can be considered the 0ᵗʰ iteration (i.e. where `i=0`)
	*icon = ((uwchar_t)(seq[0]) & head_byte_mask);

	for (int8_t i = 1; i < seq_len; i++) {
		*icon = (*icon << 6) | (seq[i] & cont_byte_mask);
	}

	/* ——————————————————————————————————————————————————————————————— */

	assert(2 <= seq_len && seq_len <= 4);
	return seq_len;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— parseEscapeSeq() ————————————————————————————————————————————————————————————————————————————————————————————— */

static inline int8_t parseEscapeSeq(char *const bufptr, const char *const p_backsl, const char **const error_msg) {

	uint8_t maxlen = 0;
	const char *chr = p_backsl + 1; // note that the underlying data at `p_backsl` and `chr` is readonly

	/* ——————————————————————————————————————————————————————————————— */

	switch(*chr) {
		case'\\': *bufptr = '\\' ; return 1;
		case 'a': *bufptr = '\a' ; return 1;
		case 'b': *bufptr = '\b' ; return 1;
		case 't': *bufptr = '\t' ; return 1;
		case 'n': *bufptr = '\n' ; return 1;
		case 'v': *bufptr = '\v' ; return 1;
		case 'f': *bufptr = '\f' ; return 1;
		case 'r': *bufptr = '\r' ; return 1;
		case 'E':
		case 'e': *bufptr = '\33'; return 1;

		case 'X':
		case 'x': maxlen = 2; goto hex_esc;
		case 'u': maxlen = 4; goto hex_esc;
		case 'U': maxlen = 8; goto hex_esc;

		case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7':
			goto oct_esc;

		default	: *bufptr = CHAR_TO_LOWER(*chr); return 1;
	}

	/* ——————————————————————————————————————————————————————————————— */

oct_esc:

	/// @todo implement
	/// @todo make sure a user can't specify a nullbyte in a pattern string
	*bufptr = *chr;

	*error_msg = "octal escapes not implemented";
	return -1;

	/* ——————————————————————————————————————————————————————————————— */

hex_esc:

	/// @todo implement
	(void)maxlen;
	*bufptr = *(++chr);

	*error_msg = "hex escapes not implemented";
	return -1;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— parseByte() —————————————————————————————————————————————————————————————————————————————————————————————————— */

#define SAFE_DECREMENT_SIZE(var) ((var) = (((var) == 0) ? SIZE_MAX : ((var) - 1)))
#define SAFE_INCREMENT_SIZE(var) ((var) = (((var) == SIZE_MAX) ? 0 : ((var) + 1)))

/* ——————————————————————————————————————————————————————————————— */

enum ParsingState parseByte(
	char linebuf[BUFSIZE], char patbuf[BUFSIZE], size_t *const pat_raw_len, size_t *const pat_trim_len,
	size_t *const b_read, uwchar_t *const icon, const enum ParsingState state, const char **const error_msg
) {
	const char chr = linebuf[*b_read];
	*error_msg = NULL;

	switch (state) {

		/* ——————————————————————————————————————————————————————————————— */

		case STATE_PATTERN_INDENT: { // == STATE_INIT
			switch (chr) {
				case ' ': case '\t': return state; // ignore any leading spaces

				// break if the first character after the leading spaces is ...
				case COMMENT_CHAR	: return STATE_IGNORE; // a comment
				case ASSIGNMENT_CHAR: {
					if (TRACE_ICON_PARSING) debug(WARNING, "encountered an equals sign before a pattern");

					*error_msg = "no pattern found";
					return STATE_INVALID; // an equals sign
				}

				default: {
					// note: `b_read` may underflow to -1 (i.e. SIZE_MAX), however, this is intentional,
					//		as, even if it _does_ underflow, it will be incremented by the `for (b_read = 0; ...`
					//		loop immediately afterwards
					SAFE_DECREMENT_SIZE(*b_read);	// un-consume this character (basically the same as `(*b_read)--`)
					return STATE_PATTERN_READ;		// re-parse this char with the `STATE_PATTERN_READ` state set
				}
			}

		}

		/* ————————————————————————————————————————————— */

		case STATE_PATTERN_READ: {
			switch (chr) {
				// if we hit an equals sign, the pattern is over - start parsing the icon
				case ASSIGNMENT_CHAR: return STATE_ICON_INDENT;

				case '\\': { // escape sequence
					const int8_t esc_len = parseEscapeSeq(&patbuf[(*pat_raw_len)++], &linebuf[*b_read], error_msg);

					if (esc_len == -1) {
						if (TRACE_ICON_PARSING) debug(WARNING, "invalid escape");

						assert(error_msg != NULL);
						return STATE_INVALID; // error message set by `parseEscapeSeq`
					}

					*b_read += esc_len;
					*pat_trim_len = *pat_raw_len;

					break;
				}

				case ' ': case '\t': { // parse spaces normally, except don't increment `pat_trim_len`
					patbuf[(*pat_raw_len)++] = chr;
					break;
				}

				default: { // non-space, non-escaped character
					patbuf[(*pat_raw_len)++] = CHAR_TO_LOWER(chr);
					// only increment `pat_trim_len` once we know that there's definitely a non-space char
					*pat_trim_len = *pat_raw_len;
				}
			}

			return state; // continue reading the pattern
		}

		/* ——————————————————————————————————————————————————————————————— */

		case STATE_ICON_INDENT: {
			switch (chr) {
				case ' ': case '\t': return state; // ignore any spaces between the equals and the icon
				// break if the first character after the leading spaces is a comment
				case COMMENT_CHAR: {
					if (TRACE_ICON_PARSING) debug(WARNING, "encountered a comment before an icon");

					*error_msg = "no icon found";
					return STATE_INVALID;
				}

				default: {
					(*b_read)--;			// un-consume this character
					return STATE_ICON_READ;	// and re-parse this char with the `STATE_ICON_READ` state set
				}
			}
		}

		/* ————————————————————————————————————————————— */

		case STATE_ICON_READ: {
			// now parse the next wchar we see
			/// @todo implement interpreting backslashes

			const size_t line_chars_left = BUFSIZE - *b_read;

			if (TRACE_ICON_PARSING && line_chars_left <= 4) {
				debug(DEBUG, "buf is %zu chars wide, and %zu chars have been read\nΔ = %zu",
					BUFSIZE, *b_read, line_chars_left
				);
			}

			const int8_t wchar_len = parseUTF8Seq(icon, (uchar_t*)&linebuf[*b_read], line_chars_left, error_msg);

			if (wchar_len == -1) {
				if (TRACE_ICON_PARSING) debug(WARNING, "invalid UTF-8 sequence");

				assert(error_msg != NULL);
				return STATE_INVALID; // error message set by `parseUTF8Seq` */);
			}

			*b_read += wchar_len - 1;
			return STATE_LINE_END;
		}

		/* ————————————————————————————————————————————— */

		case STATE_LINE_END: {
			switch (chr) {
				case ' ': case '\t': return state; // ignore any spaces after the icon

				// successfully end parsing if the char after the icon is a comment
				case COMMENT_CHAR: {
					if (TRACE_ICON_PARSING) debug(SUCCESS, "successfully parsed pattern and icon");
					return STATE_PARSING_SUCCESS;
				}

				default: {
					*error_msg = "icon may only be 1 character long - ignoring excess characters";
					return STATE_PARSING_SUCCESS;
				}
			}
		}

		/* ——————————————————————————————————————————————————————————————— */

		default: __builtin_unreachable(); // impossible case

		/* ——————————————————————————————————————————————————————————————— */
	}

	__builtin_unreachable();
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— readIconConfigFile() ————————————————————————————————————————————————————————————————————————————————————————— */

#define PRINT_CONFIG_ERROR(fmt, ...) \
	fprintf(stderr, ("%s: " fmt "\n"), argv0 __VA_OPT__(, __VA_ARGS__));

bool readIconConfigFile(const char *const config_path) {

	FILE *const config_file = fopen(config_path, "r");

	if (config_file == NULL) {
		PRINT_CONFIG_ERROR("failed to open config file: '%s': %s", config_path, strerror(errno));
		return false;
	}

	size_t icon_alloc_counts[ICTYPE_COUNT] = {0};

	/* ——————————————————————————————————————————————————————————————— */

	char linebuf[BUFSIZE] = {0};
	uint32_t lineno = 0;

	// read until fgets() returns NULL (EOF or error)
	while (errno = 0, fgets(linebuf, sizeof(linebuf), config_file) != NULL) {
		lineno++;

		char patbuf[BUFSIZE] = {0};

		size_t pat_raw_len	= 0; /** Length of the pattern, including any trailing spaces. */
		size_t pat_trim_len	= 0; /** Length of the pattern, excluding all trailing spaces. */

		uwchar_t icon = NO_ICON;

		const char *error_msg = NULL;
		enum ParsingState state = STATE_INIT;

		/* ——————————————————————————————————————————————————————————————— */

		/// Number of bytes read.
		size_t b_read;
		for (b_read = 0; linebuf[b_read] != '\n' && linebuf[b_read] != '\0'; SAFE_INCREMENT_SIZE(b_read)) {
			#if TRACE_ICON_PARSING
				const char chr_to_parse = linebuf[b_read];
				const size_t bytes_before = b_read;
				const char *const state_before = STRINGIFY_STATE(state);
			#endif

			state = parseByte(linebuf, patbuf, &pat_raw_len, &pat_trim_len, &b_read, &icon, state, &error_msg);

			#if TRACE_ICON_PARSING
				const char *const state_after = STRINGIFY_STATE(state);
				if (bytes_before != (size_t)(-1) && chr_to_parse != '#') PRINT_BYTE_TRACE();
			#endif

			if (state == STATE_IGNORE || state == STATE_INVALID ||	// failed to read pattern/icon
				state == STATE_PARSING_SUCCESS						// pattern/icon successfully read
			) break;
			// else continue;
		}

		/* ——————————————————————————————————————————————————————————————— */

		if (state == STATE_IGNORE) continue;

		if (pat_raw_len == 0) {
			assert(state == STATE_INIT || state == STATE_INVALID);
			continue;
		}

		if (icon == NO_ICON) {
			error_msg = "no icon found in line (no equals sign found)";
			state = STATE_INVALID;
		}

		if (error_msg != NULL) {
			const char *const prefix = state == STATE_INVALID ? "error" : "warning";
			PRINT_CONFIG_ERROR("%s:%u : %s: %s", config_path, lineno, prefix, error_msg);
			/** @todo implement */ // fprintf(stderr, "%5d | %-5s | %*s^\n", lineno, linebuf, (int)b_read, "");
			continue;
		}

		patbuf[pat_trim_len] = '\0';

		/* ——————————————————————————————————————————————————————————————— */

		static const IconType type_map[2][2] = {
			{ ICTYPE_FILENAME, ICTYPE_FILE_EXT },
			{ ICTYPE_DIRNAME , ICTYPE_DIR_EXT  }
		};

		IconType ic_type;
		char *patptr = patbuf;

		const bool is_dir = patbuf[pat_trim_len - 1] == '/';
		const bool is_ext = patbuf[0] == '*' && patbuf[1] == '.';

		ic_type = type_map[is_dir][is_ext];

		if (is_dir) patptr[--pat_trim_len] = '\0';
		if (is_ext) patptr += 2, pat_trim_len += 2;

		/* ——————————————————————————————————————————————————————————————— */

		if (ICON_DEFS_COUNTS[ic_type] + 1 > icon_alloc_counts[ic_type]) {
			MULT_BY_1_5_DEFAULT(icon_alloc_counts[ic_type], INIT_DEFS_COUNT);

			ICON_DEFINITIONS[ic_type] = erealloc(
				ICON_DEFINITIONS[ic_type],
				icon_alloc_counts[ic_type] * sizeof(Icon)
			);
		}

		Icon *const ic_obj = &ICON_DEFINITIONS[ic_type][ICON_DEFS_COUNTS[ic_type]++];
		*ic_obj = (Icon){ // `memcpy(emalloc(...)...)` is basically `strdup`, except we alr know the length
			.pattern = memcpy(emalloc(pat_trim_len + 1), patptr, pat_trim_len + 1),
			.icon = (icon_t)icon,
		};

		/* ——————————————————————————————————————————————————————————————— */

		if (DO_DEBUG_ICONS && (DEBUG_N_ICONS == -1 || ICON_DEFS_COUNTS[ic_type] < DEBUG_N_ICONS)) {
			debug(TRACE, "%s : %3zu : %-*s = %lc",
				STRINGIFY_IC_TYPE(ic_type),
				ICON_DEFS_COUNTS[ic_type] - 1,
				/*max_len=*/ 20, ic_obj->pattern,
				ic_obj->icon
			);
		}
	}

	/* ——————————————————————————————————————————————————————————————— */

	if (errno != 0) {
		PRINT_CONFIG_ERROR("%s: error occurred while reading file", config_path);

		fclose(config_file);
		return false;
	}

	if (fclose(config_file) == EOF) {
		PRINT_CONFIG_ERROR("failed to close config file: '%s': %s", config_path, strerror(errno));
		return false;
	}

	for (IconType ic_type = 0; ic_type < ICTYPE_COUNT; ic_type++) {
		Icon		**const p_icon_arr	 = &ICON_DEFINITIONS[ic_type];
		const size_t *const p_icon_count = &ICON_DEFS_COUNTS[ic_type];

		if (*p_icon_arr == NULL || *p_icon_count == 0) continue;

		if (*p_icon_count + 1 > icon_alloc_counts[ic_type]) {
			*p_icon_arr = erealloc(*p_icon_arr, MULT_BY_1_5(icon_alloc_counts[ic_type]) * sizeof(Icon));
		}

		(*p_icon_arr)[*p_icon_count] = END_OF_ICONS;
	}

	/* ——————————————————————————————————————————————————————————————— */

	if (DO_DEBUG_ICONS) {
		dline();
		for (IconType ic_type = 0; ic_type < ICTYPE_COUNT; ic_type++) {
			const size_t max_len = DEBUG_N_ICONS == -1 ? ICON_DEFS_COUNTS[ic_type] : DEBUG_N_ICONS;
			if (max_len == 0) continue;

			debug(DEBUG, "%s : %3zu", STRINGIFY_IC_TYPE(ic_type), ICON_DEFS_COUNTS[ic_type]);

			for (size_t i = 0; i < max_len; i++) {
				const Icon icon = ICON_DEFINITIONS[ic_type][i]; (void)icon;
				debug(INFO, "%3zu : %-*s = %lc", i, 30, icon.pattern, icon.icon);
			}

			if (ic_type != ICTYPE_COUNT - 1) dline(60);
		}
		dline();
	}

	/* ——————————————————————————————————————————————————————————————— */

	return true;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// spell:ignore backsl
// spell:ignoreRegexp /(?<=\s"-)W\B/g
