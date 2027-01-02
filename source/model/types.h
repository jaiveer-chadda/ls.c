/// @file model/types.h

#ifndef TYPES_H
#define TYPES_H

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#include <git2.h>
#include <stddef.h>
#include <stdbool.h>
#include <inttypes.h>

#include <sys/stat.h>
#include <sys/mount.h>

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#include <errno.h>

#ifdef ELAST
#	if UINT8_MAX >= ELAST
#		define error_t__ uint8_t
#		define ERROR_T_FMT "hhu"
#	elif UINT16_MAX >= ELAST
#		define error_t__ uint16_t
#		define ERROR_T_FMT "hu"
#	else
#		define error_t__ unsigned int
#		define ERROR_T_FMT "u"
#	endif
#else
#	define error_t__ unsigned int
#	define ERROR_T_FMT "u"
#	if __STDC_VERSION__ >= 202300L
#		warning ELAST not defined
#	else
#		pragma message "ELAST not defined"
#	endif
#endif

typedef error_t__ error_t; /** An unsigned integer guaranteed to be large enough to hold an `errno`. */

#undef error_t__

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#include "consts.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define st_btimespec st_birthtimespec
#define st_btime	 st_btimespec.tv_sec

/* ——————————————————————————————————————————————————— */

typedef struct GitInfo			GitInfo;
typedef struct GitBranchInfo	GitBranchInfo;

typedef struct XATList XATList;	typedef struct XATInfo XATInfo;
typedef struct ACLList ACLList;	typedef struct ACLInfo ACLInfo;

/**
 * @struct TimeInfo
 * @brief Information about a file's time.
 *
 * Contains the string that should be used to display the time, as well as the colour that that string should be
 * printed in.
 */
typedef struct TimeInfo			TimeInfo;
/**
 * @struct FileStat
 * @brief The primary information about a file.
 *
 * Contains the most essential information about a file, all of which is taken from the file's `dirent` struct.
 *
 * Also contains pointers to two other structs: `stat`, and `FileStatFields`.
 *
 * The `stat` pointer points to the struct which was returned after the `stat`/`lstat` syscall was run on this file.
 * In cases where we are able to get `dirent` information for the file, but not `stat` info (usually due to lack of
 *	permission), then both `stat* s` and `FileStatFields* f` will be set to `NULL`.
 *
 * This is done in order to limit the about of memory allocated for each file, especially when we can't access the
 *	information that would fill that memory.
 */
typedef struct FileStat			FileStat;
/**
 * @struct MountInfo
 * @brief Holds info about a mount point.
 *
 * Contains as much information as could be needed/wanted by the user to fully describe a mount point and its
 *	associated file system.
 *
 * `MountInfo::flags` is currently unused, as it's a lot of information to pack into a very small space.
 *	@todo implement the displaying of `MountInfo::flags`.
 *
 * @var MountInfo::fromname	Where the filesystem is mounted from (usually in the form `/dev/disk...`).
 * @var MountInfo::typename	String name of the type of filesystem (`devfs`, `autofs`, etc.).
 * @var MountInfo::owneruid	UID of the user that mounted the filesystem.
 * @var MountInfo::flags	Copy of mount-exported flags.
 */
typedef struct MountInfo		MountInfo;
/**
 * @struct TargetInfo
 * @brief Basic information about the target of a symlink.
 *
 * Contains just enough information to display a symlink/alias's target after the arrow.
 *	- E.g. `source_link -> /path/to/target_path`
 *
 * The target is being stored as a seperate struct, so that the memory for this information doesn't have to be
 *	allocated for every single file, and will only be allocated when the source file is a link of some sort.
 *
 * @var TargetInfo::path	 The contents of the link - needed to print the basic arrow & path.
 * @var TargetInfo::colour	 The colour with which the file (i.e. the file's basename) should be printed.
 * @var TargetInfo::suffix	 The file suffix which should be printed after the filename (e.g. `/`, `*`, `=`, etc.).
 * @var TargetInfo::is_apple Whether the source of this link is a symbolic link, or an Apple alias file.
 */
typedef struct TargetInfo		TargetInfo;
/**
 * @struct FileStatFields
 * @brief Detailed information about a file, sourced from the `stat`/`lstat` syscalls.
 *
 * Contains more detailed information about a file than can be read from a `dirent` or `stat` object. All the info
 *	stored in this struct is calculated and assigned manually at runtime, by parsers implemented in this project.
 */
typedef struct FileStatFields	FileStatFields;

/* ——————————————————————————————————————————————————— *///

typedef intmax_t any_t		; /** Any value. */

typedef uint32_t flag_t		; /** The user/system defined flag/flags associated with a file. */
typedef wchar_t	 icon_t		; /** A single multibyte character defining the icon printed before a file's name. */
typedef int16_t	 namlen_t	; /** The length of a name or path. */
typedef uint8_t  branchlen_t; /** The length of a git branch's name. */

typedef char *link_t; /** The path held by a symlink. */
typedef char  suff_t; /** A file's suffix. Can be one of: `/`, `@`, `*`, `=`, `|`, `%` */
typedef char  unit_t; /** The unit of a file's size. Also used to denote whether a size is zero, or is maj,min. */
typedef char  xat_flag_t; /** The flag components of an xattr's name. */

typedef char  name_t[MAX_NAME_LEN];		/** `char  name_t[MAX_NAME_LEN]` = 255 */
typedef char  path_t[MAX_PATH_LEN];		/** `char  path_t[MAX_PATH_LEN]` = 1024 */
typedef char sizestr[MAX_SIZE_LEN];		/** `char sizestr[MAX_SIZE_LEN]` = 10 */
typedef char modestr[MODE_STR_LEN];		/** `char modestr[MODE_STR_LEN]` = 12 */
typedef char mttyp_t[MNT_TYPE_LEN];		/** `char mttyp_t[MNT_TYPE_LEN]` = 16 */
typedef char timestr[MAX_TIME_LEN];		/** `char timestr[MAX_TIME_LEN]` = `(1 << 5)` = 32 */
typedef char ugidstr[MAX_UGID_LEN];		/** `char ugidstr[MAX_UGID_LEN]` = `(1 << 5)` = 32 */
typedef bool lines_t[RECURSION_LIMIT];	/** `bool lines_t[RECURSION_LIMIT]` = 16 */

/** `char flagstr[(FLAG_NAME_MAX_LEN + 1) * MAX_FLAG_COUNT]` = 210
 * @note The `+1` is for each of the intermediate commas, and then one more for the nullbyte. */
typedef char flagstr[(FLAG_NAME_MAX_LEN + 1) * MAX_FLAG_COUNT];

/** `char CLIFlag_t[MAX_OPT_FLAG_LEN + STRLEN("--do-") + 1]` = `20 + 6` = 26 */
typedef char CLIFlag_t[MAX_OPT_FLAG_LEN + STRLEN("--do-") + 1];

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/**
 * @enum TimeType
 * @brief A lookup table to determine which time type is being referenced.
 *
 * Contains 4 types and a count:
 * - `A_TIME`(0): Access		time: The time the file's contents were last accessed.
 * - `M_TIME`(1): Modification	time: The time the file's contents were last modified.
 * - `C_TIME`(2): Change		time: The time the file's inode information was last changed.
 * - `B_TIME`(3): Birth			time: The time the file was originally created.
 * - `TIME_COUNT`(4): The number of types in the enum.
 */
typedef enum TimeType {
	A_TIME,	 /** [A]ccess time		 - Time a file's contents were last accessed. */
	M_TIME,	 /** [M]odification time - Time the contents of a file were last modified. */
	C_TIME,	 /** [C]reation time	 - Time the inode information of a file was last changed. */
	B_TIME,	 /** [B]irth time		 - Time the file was created (birthed). */
	TT_COUNT
} TimeType; // spell:ignoreRegexp /(?<=\[[A-Z]\])\w+/g

/* ——————————————————————————————————————————————————— */

typedef enum FlagType {
	FT_BASE, /** `--flags=raw`	 - Print flags as C-defined raw names	- e.g. `"SF_NOUNLINK"`	- max 13 chars long. */
	FT_LONG, /** `--flags=long`	 - Print flags as long names			- e.g. `"snounlink"`	- max 10 chars long. */
	FT_SHRT, /** `--flags=short` - Print flags as short abbreviations	- e.g. `"sunln"`		- all  5 chars long. */
	FT_TINY, /** `--flags=tiny`	 - Print flags as tiny, 2-char abbrs	- e.g. `"su"`			- all  2 chars long. */
	FT_COUNT
} FlagType;

/* ——————————————————————————————————————————————————— */

/**
 * @enum SortByField
 * @brief The fields by which outputs can be sorted, using the `--sort`/`--sort-by` flag.
 */
typedef enum SortByField {
	SB_DEFAULT,	/** Sort by the default sorting order (usually by name). */
	SB_NONE	,	/** Don't sort files at all - leave them in the order defined by the OS, or by argument order. */

	SB_NAME	, /** Sort lex12ly by a file's name. Dotfiles first, then alphabetically, with all numbers in order. */
	SB_SIZE	, /** Sort by a file's size. */
	SB_TIME	, /** Sort by the time being displayed (modification time by default). */
	SB_INODE, /** Sort by a file's inode number. */
	SB_DEVNO, /** Sort by the device number of the file's filesystem. */
	SB_UID	, /** Sort by a file's owner's UID. */
	SB_GID	, /** Sort by a file's group's GID. */
	SB_NLINK, /** Sort by the number of links a file has. */
	SB_FLAGS, /** Sort by a file's user/super-user defined flags (sorts numerically by the raw hex flags). */
	SB_TYPE	, /** Sort files by their type defined in the first two digits of a file's octal mode. */
	SB_MODE	, /** Sort files by their permissions (sorts numerically by raw hex mode, excluding filetype). */
	/* SB_COUNT */
} SortByField;

/* ——————————————————————————————————————————————————————————————— */

typedef enum XattrFlagChar {
	XC_CONTENT_DEP	  = 'C', XC_NO_CONTENT_DEP	= 'c', // attr depends on file contents & should be recreated on change
	XC_NEVER_PRESERVE = 'N', XC_PRESERVE		= 'n', // never preserve the attr when copying
	XC_NO_EXPORT	  = 'P', XC_EXPORT			= 'p', // don't export or share the attr
	XC_SYNCABLE		  = 'S', XC_NOT_SYNCABLE	= 's', // preserve the attr during synchronisation (i.e. w/ iCloud)
	XC_ONLY_BACKUP	  = 'B', XC_NO_BACKUP		= 'b', // only preserve the attr during backups
	XC_ONLY_SAVING	  = 'X', XC_NO_SAVING		= 'x', // only preserve the attr during saving and backups
} XattrFlagChar;

typedef enum XattrFlag {
	XF_CONTENT_DEP		= (1 << 0), XF_NO_CONTENT_DEP	= (1 <<	 6),
	XF_NEVER_PRESERVE	= (1 << 1), XF_PRESERVE			= (1 <<	 7),
	XF_NO_EXPORT		= (1 << 2), XF_EXPORT			= (1 <<	 8),
	XF_SYNCABLE			= (1 << 3), XF_NOT_SYNCABLE		= (1 <<	 9),
	XF_ONLY_BACKUP		= (1 << 4), XF_NO_BACKUP		= (1 <<	10),
	XF_ONLY_SAVING		= (1 << 5), XF_NO_SAVING		= (1 <<	11),
} XattrFlag;

typedef enum XattrType { XT_PLIST, XT_DATE, XT_MACL, XT_STR, XT_ARR, XT_COUNT } XattrType;

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !TYPES_H */

// spell:ignore snounlink sunln
