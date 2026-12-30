/// @file model/consts.h

#ifndef CONSTS_H
#define CONSTS_H

// Includes all the `MAX...LEN` constants, but also the `DIR` struct
#include <dirent.h>
#include <limits.h>

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define STRLEN(str) ((size_t)((sizeof((str)) / sizeof((str)[0])) - 1))

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/** The name of this program - used to print error messages as a fallback, when `argv[0]` can't be parsed correctly. */
#define PROGRAM_NAME "lk"
#define DOTDIR "." /** An abbreviation representing the current directory being referenced by the program. */
#define BASE_10 10 /** A clarifying constant, passed to `strtol`. */

/* —————————————————————————————————————————————————————— */

#define RECURSION_LIMIT 16 /** @brief The maximum number of levels the program is allowed to recuse. */

/** @brief How many children of a directory to allocate memory for, before we know the final child count. */
#define INIT_CHILD_COUNT 2

/**
 * @brief The maximum number of files that APFS will allow in a single folder.
 *
 * And therefore the maximum number of children (child/sub files) that a directory can have.
 *
 * ---
 *
 * `MAX_CHILD_COUNT` = `INT32_MAX` = `(1 << ((1 << 5) - 1)) - 1` = `2,147,483,647 files` ≈ `2.1 GB`
 */
#define MAX_CHILD_COUNT ((signed int)((1l << ((1l << 5) - 1)) - 2))

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/** @brief The maximum length of an option's long flag (excluding the leading `--`, but including the nullbyte). */
#define MAX_OPT_FLAG_LEN 20
/** @brief The maximum number of long flags that an option can have. */
#define MAX_OPT_FLAG_NUM 3

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/** @brief The maximum length a filename can be on Darwin (macOS/some BSD) machines (255 B). */
#define MAX_NAME_LEN MAXNAMLEN

/** @brief The maximum length a path can be on Darwin (macOS/some BSD) machines (1024 B). */
#define MAX_PATH_LEN MAXPATHLEN

#define MNT_TYPE_LEN MFSTYPENAMELEN	/** @brief The maximum number of characters that a mount point's type can be. */

/* —————————————————————————————————————————————————————— */

#define MAX_FLAG_COUNT 15	/** The maximum number of possible user and super-user flags on macOS. */

#define FLAG_BASE_NAME_MAX	STRLEN("SF_RESTRICTED")	/** The max len	of a base  flag name (exc `\0`) = `13`. */
#define FLAG_LONG_NAME_MAX	STRLEN("restricted")	/** The max len	of a long  flag name (exc `\0`) = `10`. */
#define FLAG_SHRT_NAME_LEN	STRLEN("restr")			/** The length	of a short flag name (exc `\0`) =  `5`. */
#define FLAG_TINY_NAME_LEN	STRLEN("rs")			/** The length	of a tiny  flag name (exc `\0`) =  `2`. */

#define FLAG_NAME_MAX_LEN	FLAG_BASE_NAME_MAX		/** The longest flag name len (`SF_RESTRICTED`	= `13`). */

/* —————————————————————————————————————————————————————— */

#define OCT_MODE_LEN 6	/** @brief The length of the mode (including type) when written in octal (e.g. `040755`). */
#define MODE_STR_LEN 12	/** @brief The length of the human-readable mode string (e.g. `drwxr-xr-x@+`). */

/**
 * @brief The length of the string displaying a file's size.
 *
 * The longest size string possible (not including the unit) is `999.9` (5 + 1 = 6 bytes).
 */
#define MAX_SIZE_LEN 16

/**
 * @brief The maximum length of a user or group name.
 *
 * This also doesn't hit the theoretical max (`2^8` = `256`), but nothing's ever gonna be that long,
 *  and macOS' GUI only allows you to create usernames of length `2^5` (32) anyways.
 */
#define MAX_UGID_LEN (1 << 5)

/**
 * @brief The maximum size an evaluated time string is allowed to be.
 *
 * Set to an arbitrary length of `2^5` = `32`.
 *
 * @todo You could theoretically go over with a string like `Wednesday 19 September 26  02:41 pm` (35 + 1 = 36),
 *		but I'll handle that when I implement custom time format strings.
 */
#define MAX_TIME_LEN (1 << 5)

#define MAX_GIT_BRANCH_LEN (1 << 8)

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !CONSTS_H */
