/// @file utils/strbuilder.c

#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include <string.h>
#include <stdbool.h>

#include "malloc.h"
#include "debugging.h"
#include "strbuilder.h"

/* —— Definitions —————————————————————————————————————————————————————————————————————————————————————————————————— */

struct b__strbuilder {
	char *root, *head;
	size_t size;
};

/* ——————————————————————————————————————————————————————————— */

#ifdef MULT_BY_1_5
#	undef MULT_BY_1_5
#endif

/**
 * @brief Approximately multiply a number by 1.5.
 *
 * This version differs to the one defined in `malloc.h` in the case where `var` is `0`.
 *
 * ---
 *
 * @returns
 *	- `var == 0` → `var = 1`
 *
 *	- `var == 1` → `var = 1`
 *
 *	- `var >= 2` → `var += (var >> 1)`
 */
#define MULT_BY_1_5(var)\
	((var) += ((var) <= 1 ? 1 : (var) >> 1)) \

/** @brief Find the current strlen of the string stored at `p_sb` */
#define length(p_sb) ((size_t)((p_sb)->head - (p_sb)->root))

#define sb_endstr(p_sb) do {	\
	sb_realloc((p_sb), 1);		\
	*(p_sb)->head = '\0';		\
} while (0)

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Static Functions ————————————————————————————————————————————————————————————————————————————————————————————— */

static inline void sb_realloc(StringBuilder p_strb, const size_t increase) {
	// If we already have enough memory, dont try adding any more.
	if (p_strb->size >= length(p_strb) + increase) return;

	// Keep multiplying the size until we have enough allocated memory to fit the requested amount.
	while (p_strb->size < length(p_strb) + increase) MULT_BY_1_5(p_strb->size);
	assert(p_strb->size > 0, "the while loop above shouldn't be able to yield a size < 1");

	// Note down how man bytes we've written to memory already,
	//	since this info won't be correct if `root` changes during reallocation.
	const size_t len = length(p_strb);

	// Reallocate as much memory as we need.
	// Note: If `size` was left uninitialised (i.e. as `0`), then `root` will be `NULL`.
	//	 When `realloc` is given `NULL` as its first argument, it acts like `malloc`, and assigns new memory for us.
	p_strb->root = erealloc(p_strb->root, p_strb->size);

	// Move the head of the string to the new location of `root`.
	p_strb->head = p_strb->root + len;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— sb_init() & sb_free() ———————————————————————————————————————————————————————————————————————————————————————— */

StringBuilder b__init(const size_t size) {
	StringBuilder p_strb = emalloc(sizeof(struct b__strbuilder));
	char *const root = size != 0 ? emalloc(size) : NULL;

	*p_strb = (struct b__strbuilder){
		.root = root, .head = root,
		.size = size
	};

	return p_strb;
}

/* ——————————————————————————————————————————————————————————————— */

void sb_free(StringBuilder p_strb) {
	if (p_strb->root != NULL) {
		efree((void*)p_strb->root);
	}

	efree((void*)p_strb);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Adder Functions —————————————————————————————————————————————————————————————————————————————————————————————— */

size_t b__addstr(StringBuilder p_strb, const char *const src, size_t size) {
	if (size == 0) size = strlen(src);

	sb_realloc(p_strb, size);

	memcpy(p_strb->head, src, size);
	p_strb->head += size;

	return size;
}

/* ——————————————————————————————————————————————————————————————— */

size_t sb_addchr(StringBuilder p_strb, const char chr) {
	sb_realloc(p_strb, 1);

	*p_strb->head++ = chr;
	return 1;
}

/* ——————————————————————————————————————————————————————————————— */

size_t sb_prestr(StringBuilder p_strb, const char *const src, const size_t size) {
	if (size == 0) return 0;

	sb_realloc(p_strb, size);

	memmove(p_strb->root + size, p_strb->root, length(p_strb));
	memcpy(p_strb->root, src, size);

	p_strb->head += size;

	return size;
}

/* ——————————————————————————————————————————————————————————————— */

size_t sb_prechr(StringBuilder p_strb, const char chr) {
	return sb_prestr(p_strb, (char[2]){ chr }, 1);
}

/* ——————————————————————————————————————————————————————————————— */

size_t sb_addwchr(StringBuilder p_strb, const wchar_t wchr) {
	char byte_str[MB_LEN_MAX] = {0}; // multibyte string
	const size_t byte_strlen = wcrtomb(byte_str, wchr, NULL); // [wcr]to[mb] == [wide char] to [multibyte]

	if (byte_strlen == (size_t)-1) {
		debug(ERROR, "failed to convert wchar to byte string");
		return 0;
	}

	return sb_addstr(p_strb, byte_str, byte_strlen);
}

/* ——————————————————————————————————————————————————————————————— */

size_t sb_addwstr(StringBuilder p_strb, const wchar_t *const wstr) {
	return sb_printf(p_strb, "%S", wstr);
}

/* ——————————————————————————————————————————————————————————————— */

size_t sb_addcol(StringBuilder p_strb, const Colour col) {
	uint8_t col_size = 0;
	const char *const ansi_str = getcollen(col, &col_size);

	return sb_addstr(p_strb, ansi_str, col_size);
}

/* ——————————————————————————————————————————————————————————————— */

size_t sb_memset(StringBuilder p_strb, const int val, const size_t len) {
	sb_realloc(p_strb, len);
	memset(p_strb->head, val, len);

	p_strb->head += len;
	return len;
}

/* ——————————————————————————————————————————————————————————————— */

__attribute__((format(printf, 2, 3)))
size_t sb_printf(StringBuilder p_strb, const char *restrict fmt, ...) {

	va_list va_args;
	// `fmt` is the last known fixed argument
	va_start(va_args, fmt);

	// fill this buffer with the output of `vasprintf`
	char *pbuffer;

	// `v` = accepts a [v]ariadic `va_list` object
	// `a` = [a]llocates enough memory for the buffer
	// `s` = puts the output in a [s]tring
	const int b_written = vasprintf(&pbuffer, fmt, va_args);
	alloced(pbuffer); // mark that `vasprintf` allocated a pointer stored in `pbuffer`

	// free the memory associated with `va_args`
	va_end(va_args);

	if (b_written == -1) {
		debug(FATAL, "vasprintf could not allocate enough memory"); stacktrace();
		abort(); __builtin_unreachable();
	}

	// add the contents of the buffer to the string builder, using the standard `sb_addstr`
	sb_addstr(p_strb, pbuffer, b_written);

	// free the locally allocated buffer used for storing the `vasprintf` output
	efree(pbuffer);

	return b_written;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Output Functions ————————————————————————————————————————————————————————————————————————————————————————————— */

size_t sb_fputsf(StringBuilder p_strb, FILE *const file, const bool do_free) {
	const size_t len = length(p_strb);
	fwrite(p_strb->root, sizeof(char), len, file);

	if (do_free) sb_free(p_strb);
	return len;
}

/* ——————————————————————————————————————————————————————————————— */

char *sb_strcpy(StringBuilder p_strb, char *const buffer) {
	sb_endstr(p_strb);
	memcpy(buffer, p_strb->root, length(p_strb) + 1);

	sb_free(p_strb);
	return buffer;
}

/* ——————————————————————————————————————————————————————————————— */

char *sb_strdup(StringBuilder p_strb) {
	if (p_strb == NULL) return NULL;
	return sb_strcpy(p_strb, emalloc(length(p_strb) + 1));
}

/* ——————————————————————————————————————————————————————————————— */

// should be used carefully & sparingly
char *sb_strptr(StringBuilder p_strb) {
	return p_strb->root;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Util Functions ——————————————————————————————————————————————————————————————————————————————————————————————— */

void sb_clear(StringBuilder p_strb) {
	p_strb->head = p_strb->root;
}

size_t sb_delete(StringBuilder p_strb, const size_t n) {
	p_strb->head -= n;
	return n;
}

size_t sb_length(const StringBuilder p_strb) {
	return length(p_strb);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// spell:ignore strb llocates
