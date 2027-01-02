/// @file features/mode/xattr/_xattr.h

#ifndef XATTR_H_
#define XATTR_H_

#include <stddef.h>
#include "strbuilder.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define VAL_CONTAINS_NL		((size_t)-1)

#define FLAG_DATA_LEN		2
#define UUID_DATA_LEN		16
#define MACL_DATA_LEN		(UUID_DATA_LEN + FLAG_DATA_LEN)

#define LUD_DATA_LEN		16
#define PL_DATA_MINLEN		16
#define PL_DATA_BEGIN_CHR	'\1'

#define BYTE_ARRAY_MAXLEN	16	/*TODO*/

/* ——————————————————————————————————————————————————————————————— */

StringBuilder format_plist(const char *const plist, const size_t pl_len);

StringBuilder parse_macl		 (size_t *const width,	const char *const data, const size_t len);
StringBuilder parse_bplist		 (						const char *const data, const size_t len);
StringBuilder parse_utf8_escaped (size_t *const width,	const char *const data, const size_t len);
StringBuilder parse_lastuseddate (size_t *const width,	const char *const data					);
StringBuilder parse_byte_array	 (size_t *const width,	const char *const data, const size_t len);

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !XATTR_H_ */
