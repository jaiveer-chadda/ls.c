/// @file utils/strbuilder.h

#ifndef STRBUILDER_H
#define STRBUILDER_H

#include <stdio.h> // FILE
#include "graphics/colour/colour-object.h" // Colour

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— typedefs ————————————————————————————————————————————————————————————————————————————————————————————————————— */

typedef struct b__strbuilder *const StringBuilder;

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Function Declarations ———————————————————————————————————————————————————————————————————————————————————————— */

StringBuilder b__init(const size_t size);
void sb_free(StringBuilder p_strb);

size_t b__addstr(StringBuilder p_strb, const char *const src, const size_t size);
size_t sb_prestr(StringBuilder p_strb, const char *const src, const size_t size);
size_t sb_addchr(StringBuilder p_strb, const char chr);
size_t sb_prechr(StringBuilder p_strb, const char chr);

size_t sb_addcol(StringBuilder p_strb, const Colour col);
size_t sb_memset(StringBuilder p_strb, const int val, const size_t len);
size_t sb_printf(StringBuilder p_strb, const char *restrict fmt, ...) __attribute__((format(printf, 2, 3)));

size_t sb_addwchr(StringBuilder p_strb, const wchar_t wchr);
size_t sb_addwstr(StringBuilder p_strb, const wchar_t *const wstr);

size_t sb_fputsf(StringBuilder p_strb, FILE *const file, const bool do_free);
char * sb_strcpy(StringBuilder p_strb, char *const buffer);
char * sb_strdup(StringBuilder p_strb);
char * sb_strptr(StringBuilder p_strb);

void   sb_clear (StringBuilder p_strb);
size_t sb_delete(StringBuilder p_strb, const size_t n);
size_t sb_length(const StringBuilder p_strb);

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— sb_init() ———————————————————————————————————————————————————————————————————————————————————————————————————— */

#define arg0__sb_init(	 ) b__init((size_t)(0UL))
#define arg1__sb_init(len) b__init((size_t)(len))

#define sb_init(...) sb_init__DISPATCH(__VA_ARGS__ __VA_OPT__(,) arg1__sb_init, arg0__sb_init)(__VA_ARGS__)
#define sb_init__DISPATCH(_1, NAME, ...) NAME

/* —— sb_addstr() —————————————————————————————————————————————————————————————————————————————————————————————————— */

#define sb_addlit(p_strb, src) b__addstr((StringBuilder)(p_strb), (const char *const)(src), STRLEN(src))
#define sb_prelit(p_strb, src) sb_prestr((StringBuilder)(p_strb), (const char *const)(src), STRLEN(src))

/* ——————————————————————————————————————————————————————————————— */

#define arg2__sb_addstr(p_strb, src		 ) b__addstr((StringBuilder)(p_strb), (const char *const)(src), (size_t)(0))
#define arg3__sb_addstr(p_strb, src, size) b__addstr((StringBuilder)(p_strb), (const char *const)(src), (size_t)(size))

#define sb_addstr__DISPATCH(_1, NAME, ...) NAME
#define sb_addstr(p_strb, src, ...) \
	sb_addstr__DISPATCH(__VA_OPT__(__VA_ARGS__,) arg3__sb_addstr, arg2__sb_addstr) \
		(p_strb, src __VA_OPT__(, __VA_ARGS__))

/* —— sb_fputsf() —————————————————————————————————————————————————————————————————————————————————————————————————— */

#define sb_fputs(p_strb, file) sb_fputsf((StringBuilder)(p_strb), (FILE *const)(file), false)
#define sb_putsf(p_strb		 ) sb_fputsf((StringBuilder)(p_strb), stdout, true)
#define  sb_puts(p_strb		 ) sb_fputsf((StringBuilder)(p_strb), stdout, false)

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !STRBUILDER_H */

// spell:ignore strb
