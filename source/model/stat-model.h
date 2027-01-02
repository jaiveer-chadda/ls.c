/// @file model/stat-model.h

#ifndef STAT_MODEL_H
#define STAT_MODEL_H

#include "types.h"
#include "graphics/graphics.h"

/* —— FileStat (main) —————————————————————————————————————————————————————————————————————————————————————————————— */

/*
 * DO NOT USE IN ANY PRODUCTION CODE!
 *
 * These macros are purely used as a quick reference to determine the size of each of the below structs.
 *	Note: `[]` is included at the end of each statement to prevent any of these statements ever being valid C.
 */
#ifdef DEBUG_MODE
#	define _FILESTAT_SIZE sizeof(FileStat)		 []
#	define _FSFIELDS_SIZE sizeof(FileStatFields) []
#	define _TARGINFO_SIZE sizeof(TargetInfo)	 []
#	define _MOUNTINF_SIZE sizeof(MountInfo)		 []
#	define _TIMEINFO_SIZE sizeof(TimeInfo)		 []
#	define _GIT_INFO_SIZE sizeof(GitInfo)		 []
#	define _GIT_REPO_SIZE sizeof(GitBranchInfo)	 []
#endif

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
struct FileStat {
	FileStat	*parent	; /** This file's parent directory, if one is known. */

	// these two fields will only point to valid objects if `stat` succeeded on this file.
	struct stat		*s	; /** Pointer to the struct returned when this file was passed to `stat`. */
	FileStatFields	*f	; /** Fields which can only be derived if the file was successfully `stat`ted. */

	// the following fields are all taken directly from `struct dirent`.
	char		*name	; /** A pointer to the place in `.path` where the file's name starts. */
	const char	*path	; /** The path to this file, relative to its topmost ancestor. */
	const char	*abspath; /** The absolute path to this file. */
	ino_t		inum	; /** The inode number for this file. */
	namlen_t	name_len; /** Length of the string pointed to by the `name` field (exc. `\0`). */
	namlen_t	abs_len	; /** Length of the string pointed to by the `abspath` field (exc. `\0`). */
	mode_t		mode	; /** The filetype and permissions (if `stat` worked) of the file. */
	bool		is_dir	; /** Whether the file should be interpreted as a directory or not. */

	// the following are fields which can be derived from just the information from `struct dirent`
	XATList		*xat	; /** A pointer to a struct containing information about this file's extended attributes. */
	ACLList		*acl	; /** A pointer to a struct containing information about this file's access control list(s). */
	suff_t		suffix	; /** The symbol to be shown after a filename. From: `/` `@` `*` `=` `|` `%`. */
	error_t		err_no	; /** The `errno` of a file, if it fails to process for some reason. */

	FileColour	file_col; /** The colour which the file should be printed in. */
	icon_t		icon	; /** The icon to be shown before a filename. */

	modestr		mode_str; /** A string representation of the file's mode (type & permissions). */
};

/* —— FileStatFields ——————————————————————————————————————————————————————————————————————————————————————————————— */

/**
 * @struct FileStatFields
 * @brief Detailed information about a file, sourced from the `stat`/`lstat` syscalls.
 *
 * Contains more detailed information about a file than can be read from a `dirent` or `stat` object. All the info
 *	stored in this struct is calculated and assigned manually at runtime, by parsers implemented in this project.
 */
struct FileStatFields {
	const TimeInfo *times[TT_COUNT]; /** Info about access, modification, change, and birth times of the file. */

	const TargetInfo *target; /** Information about the target of a link, if one exists. */
	const MountInfo	 *mount	; /** Information about a mount point. If file isn't a mount point, then NULL. */
	const GitInfo	 *git	; /** Information about a file's git branch and status. */

	const char	*size_str	; /** A string repr of the filesize. */
	const char	*flag_str	; /** A string repr of the file's user-defined flags. `NULL` if file has no flags. */
	const char	*usr_name	; /** The name of the file's owner. */
	const char	*grp_name	; /** The name of the file's group. */

	FileStat	*children	; /** If this file is a dir, then `children` points to an array of `FileStat`s. */
	int32_t		child_count	; /** The number of children that the directory has. If not a directory, then -1. */
	error_t		targ_err	; /** The errno from reading `FileStatFields::target` (not this file itself). */
	unit_t		size_unit	; /** The unit of a file's size. Also indicates if size is in `maj,min` format. */
};

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— XATInfo / ACLInfo ———————————————————————————————————————————————————————————————————————————————————————————— */

typedef struct ACLList { ACLInfo *arr; size_t count; } ACLList;
typedef struct XATList { XATInfo *arr; size_t count; } XATList;

typedef struct ACLInfo { const char *name, *value;	 } ACLInfo;
typedef struct XATInfo {
	const char *name, *value;
	size_t namelen, width;
	XattrType type;
} XATInfo;

/* —— TargetInfo ——————————————————————————————————————————————————————————————————————————————————————————————————— */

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
struct TargetInfo {
	path_t			abspath	; /** The absolute path to the target file. */
	TargetInfo		*target	; /** If the target is itself a link, then a pointer to _that_ link's target. */

	const MountInfo	*mount	; /** Information about a mount point. NULL if target isn't a mount point. */
	FileColour		colour	; /** The colour that the file should be displayed in. */

	namlen_t		path_off; /** The point in `abspath` where the raw `readlink`ed name begins. */
	int8_t			loop_to	; /** If recursive, the index of the pointed-to file. `-1` otherwise. */

	error_t			targ_err; /** The errno from reading `TargetInfo::target` (not this target itself). */
	suff_t			suffix	; /** The symbol to be shown after the target's name. */
	bool			is_hln	; /** Whether this file is a hardlink or not. */
	bool			is_apple; /** Whether the link that pointed to this target was an apple alias. */
};

/* —— MountInfo ———————————————————————————————————————————————————————————————————————————————————————————————————— */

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
struct MountInfo {
	path_t	fromname; /** Where the filesystem is mounted from (usually `/dev/disk...`). */
	mttyp_t	typename; /** Name of the type of filesystem. */
	uid_t	owneruid; /** UID of the user that mounted the filesystem. */
	flag_t	flags	; /** [Unused] Copy of mount-exported flags. */
};

/* —— GitInfo —————————————————————————————————————————————————————————————————————————————————————————————————————— */

struct GitInfo {
	GitBranchInfo  *branch; /** If file is root of a repo, a pointer to info about the repo. NULL otherwise. */
	git_status_t	status; /** The status flags of the file. */
};

struct GitBranchInfo {
	const char *branchname;
	GitBranchStatus status;
	branchlen_t branch_len;
};

/* —— TimeInfo ————————————————————————————————————————————————————————————————————————————————————————————————————— */

/**
 * @struct TimeInfo
 * @brief Information about a file's time.
 *
 * Contains the string that should be used to display the time, as well as the colour that that string should be
 * printed in.
 */
struct TimeInfo { timestr str; TimeColour colour; };

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Helper Macros ———————————————————————————————————————————————————————————————————————————————————————————————— */

/**
 * @def isValidFS
 * @brief Determine whether a `FileStat` object is valid or not.
 *
 * Firstly, check whether `p_fs` is `NULL`. If it is, then there's no object behind the pointer, and it can't be valid.
 *
 * If `p_fs` isn't `NULL`, then check if the `FileStat::name` field has been set. At every initialisation of the
 * `FileStat` object, the `name` field is always set, ∴ no `FileStat` object can be valid without it
 *
 * @param p_fs[in] A pointer to the `FileStat` object which is to be checked.
 * @return `bool` – `true` if `p_fs` points to a valid `FileStat` object, `false` otherwise.
 */
#define isValidFS(p_fs) ((bool)(		 \
	((FileStat*)(p_fs))		  != NULL && \
	((FileStat*)(p_fs))->name != NULL	 \
))

/* ——————————————————————————————————————————————————————————————— */

/**
 * @def getPathLen
 * @brief Get the length of the string held by `FileStat::path`.
 *
 * If the `FileStat` object at `p_fs` isn't valid, or if its `path` hasn't been set, then return 0.
 *
 * Otherwise, since `FileStat::name` is a pointer to a character within `FileStat::path`, find the offset between
 *	`->name` and `->path`. This is the length of the `basename` (i.e. the path without the filename). Then add the
 *	length of the filename, to get the total length of the path to the file at `p_fs`.
 *
 * @param p_fs[in] The `FileStat` object whose path's length should be determined.
 * @return `namlen_t` – The length of the path of the `FileStat` object at `p_fs`. `0` on failure.
 */
#define getPathLen(p_fs) (									\
	(namlen_t)((!isValidFS(p_fs) || (p_fs)->path == NULL)	\
		? 0													\
		: (													\
			((p_fs)->name - (p_fs)->path)					\
			+ (p_fs)->name_len								\
		)													\
	)														\
)

/* ——————————————————————————————————————————————————————————————— */

/**
 * @def isFSDir
 * @brief Determine whether a `FileStat` object references a directory or not.
 *
 * @param p_fs[in] A pointer to the `FileStat` object which should be queried about being a directory.
 * @return `bool` – `true` if `p_fs` points to a `FileStat` object representing a directory. `false` otherwise.
 *
 * @warning `isFSDir` will segfault if `p_fs == NULL`.
 */
#define isFSDir(p_fs) ((bool)(			\
	!DIRS_AS_FILES() && (p_fs)->is_dir	\
))

/* ——————————————————————————————————————————————————————————————— */

#define isAppleAlias(p_fs) ((bool)(	\
	(p_fs)				!= NULL &&	\
	(p_fs)->f			!= NULL &&	\
	(p_fs)->f->target	!= NULL &&	\
	(p_fs)->f->target->is_apple		\
))

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !STAT_MODEL_H */
