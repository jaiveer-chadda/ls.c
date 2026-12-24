/// @file features/mode/xattr/_xattr.h

#ifndef XATTR_H_
#define XATTR_H_

#include <stddef.h>

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/// @todo implement these as proper options
/*TEMP*/ #define LIST_XATTRS() true
/*TEMP*/ #define XAT_DO_COMP() false
/*TEMP*/ #define XAT_STR_LEN() true

/* ——————————————————————————————————————————————————————————————— */

#define LASTUSEDDATE_DATA_LEN 16

#define FLAG_DATA_LEN	2
#define UUID_DATA_LEN	16
#define MACL_DATA_LEN	(UUID_DATA_LEN + FLAG_DATA_LEN)

#define BYTE_ARRAY_MAXLEN 16

/* ——————————————————————————————————————————————————————————————— */

const char *format_plist(const char *const string, const size_t str_len);

const char *parse_lastuseddate(const char *const data);
const char *parse_utf8_escaped(const char *const data, const size_t len);
const char *parse_byte_array(const char *const data, const size_t len);
const char *parse_bplist(const char *const data, const size_t len);
const char *parse_macl(const char *const data, const size_t len);

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !XATTR_H_ */
