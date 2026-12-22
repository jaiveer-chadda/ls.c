/// @file features/mode/xattr/_xattr.h

#ifndef XATTR_H_
#define XATTR_H_

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define LASTUSEDDATE_DATA_LEN 16

#define FLAG_DATA_LEN	2
#define UUID_DATA_LEN	16
#define MACL_DATA_LEN	(UUID_DATA_LEN + FLAG_DATA_LEN)

/* ——————————————————————————————————————————————————————————————— */

const char *parse_lastuseddate(const char *const data);
const char *parse_bplist(const char *const data, const size_t len);
const char *parse_macl(const char *const data, const size_t len);

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !XATTR_H_ */
