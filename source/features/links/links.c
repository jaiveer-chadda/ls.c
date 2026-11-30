/// @file features/links/links.c

#include <errno.h>
#include <fcntl.h> // AT_FDCWD, AT_SYMLINK_NOFOLLOW
#include <unistd.h> // faccessat(), F_OK
#include <string.h> // strlcpy(), strrchr(), strlen(), memcpy(), memmove()

#include "malloc.h"
#include "debugging.h"
#include "options/options.h" // LINKS_TO_LINKS(), MAX_LINKS()
#include "features/features.h" // FILE_EXISTS()

/* ── Definitions & Declarations ─────────────────────────────────────────────────────────────────────────────────── */

bool resolveAppleAlias(
	path_t target_buffer, ssize_t *const target_len,
	bool *const is_valid_alias, const path_t alias_path
); // defined in features/links/apple.c

#define FILE_EXISTS(path) (faccessat(AT_FDCWD, (path), F_OK, AT_SYMLINK_NOFOLLOW) == 0)

#define PATH_IS_RELATIVE(path, pathlen) (				\
	(path)[0] == '.' && (								\
		(pathlen) == 1		||	/* path == .		*/	\
		(path)[1] == '/'	||	/* path == ./file	*/	\
		\
		(path)[1] == '.' && (							\
			(pathlen) == 2	||	/* path == ..		*/	\
			(path)[2] == '/'	/* path == ../file	*/	\
		)												\
	)													\
)

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ── ── getTargetAbsPath() ── ────────────────────────────────────────────────────────────────────────────────────— */

static inline bool getTargetAbsPath(
	bool *const is_valid, bool *const is_apple, error_t *const err_no,
	char **const target_path, ssize_t *const target_len,
	const mode_t mode, const char *const abspath, const FileStat *const parent
) {
	*is_valid = false, *is_apple = false;

	/* —— Handle Apple Aliases ———————————————————————————————— */

	if (S_ISREG(mode)) {
		// if the file's a regular file, then check if it's an apple alias - if not, then return
		//	note that reading an apple alias always gives an absolute path, so there's no need to format it
		if (!resolveAppleAlias(*target_path, target_len, is_valid, abspath)) return false;
		*is_apple = true;
		return true;
	}

	/* —— Read Raw Symlink Target ————————————————————————————— */

	assert(S_ISLNK(mode), "file isn't a regular file, so must be a symlink");
	errno = 0;

	// if the file is a symlink, then simply call `readlink` on it
	if (( *target_len = readlink(abspath, *target_path, sizeof(path_t)) ) == -1) {
		*err_no = errno;
		return false;
	}

	/* —— Path Empty / Already Absolute ——————————————————————— */

	// empty link target
	if ((*target_path)[0] == '\0') {
		*is_valid = false;
		return true;
	}

	// if the path is already an absolute path, then we just have to confirm that it's valid
	if ((*target_path)[0] == '/') {
		*is_valid = FILE_EXISTS(*target_path);
		return true;
	}

	/* —— Find Parent Path ———————————————————————————————————— */

	// we now know that the path is a relative path

	const char *parent_path;
	namlen_t parent_len = getPathLen(parent);

	// if the link file doesn't have a parent, or the parent starts with `.`,
	//	then we have to figure out the paren't absolute path manually
	if (parent == NULL || PATH_IS_RELATIVE(parent->path, parent_len)) {
		// extract just the filename from the target path
		const char *const basename = strrchr(abspath, '/');

		// if there's no basename, we'll have to let the parent be empty -
		//	we'll just have to deal with whatever consequences that follow
		if (basename == NULL) {
			debug(WARNING, "couldn't find basename of %s", abspath);
			parent_path = "";
			parent_len = 0;
		} else {
			// if we managed to find a basename, then set the barent path
			//	as the full `abspath`, but with the basename chopped off
			parent_path = abspath;
			parent_len = (namlen_t)(basename - abspath);
		}

	} else {
		parent_path = parent->path;
	}

	/* —— Construct Absolute Path ————————————————————————————— */

	// we need to have the absolute path to the link, so that we can access/parse links that aren't in $PWD
	//	so we need to recreate the link's path step by step

	// move the link path over by enough to fit its parent's path before it
	memmove(*target_path + parent_len + 1, *target_path, *target_len);
	// then copy its parent's path over
	memcpy(*target_path, parent_path, parent_len);
	// then fill in the one-byte gap with the path separator
	(*target_path)[parent_len] = '/';

	// finally, now that we have the absolute path to the target, check if it exists
	*is_valid = FILE_EXISTS(*target_path);

	// now move the `*target_path` pointer back to where the original path starts
	*target_path += parent_len + 1;

	/* —— Return —————————————————————————————————————————————— */

	return true;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ── ── getLink_internal() ── ───────────────────────────────────────────────────────────────────────────────────── */

#define RETURN_TARGET do {			\
	efree((void*)clean_abs_path);	\
	return target;					\
} while (0)

/* ——————————————————————————————————————————————————————————————— */

static inline TargetInfo *getLink_internal(
	error_t *const err_no, bool *const is_apple, bool *const is_dir, const char **const link_paths,
	const mode_t mode, const flag_t flags, const FileStat *const parent, const char *const abspath, const uint8_t depth
) {

	/* —— Prune Non-Link Files ———————————————————————————————— */

	// we're looking for symlinks or apple links (which can only be regular files), so ignore everything else
	// also ignore dataless files - we don't want to try and read them if they're not dowloaded locally
	if (!(S_ISLNK(mode) || S_ISREG(mode)) || flags & SF_DATALESS) return NULL;

	/* —— Get Target's Absolute Path —————————————————————————— */

	path_t targ_abspath = {0};
	char *target_path = targ_abspath;

	ssize_t target_len;
	bool is_valid;

	if (!getTargetAbsPath(
		&is_valid, is_apple, err_no,
		&target_path, &target_len,
		mode, abspath, parent
	)) return NULL;

	const char *clean_abs_path = NULL;
	namlen_t clean_abs_len = 0;

	// resolve . .. //
	getPureAbsPath(&clean_abs_path, &clean_abs_len, targ_abspath, strlen(targ_abspath));

	int8_t loop_to = -1;

	for (uint8_t path_i = 0; link_paths[path_i] != NULL; path_i++) {
		// compare the current absolute path to all others before it
		if (strcmp(link_paths[path_i], clean_abs_path) != 0) continue;

		// if it matches any of them, then set that depth as the loop target
		loop_to = path_i;
		break;
	}

	link_paths[depth] = clean_abs_path;

	/* —— Create Target Object & Validate ————————————————————— */

	// this memory is freed once the target is printed
	TargetInfo *const target = ecalloc(1, sizeof(TargetInfo)); /* [alloc:targinfo] - freed in `printFile` */

	strlcpy(target->abspath, targ_abspath, sizeof(path_t));
	target->path_off = (namlen_t)(target_path - targ_abspath);

	target->is_apple = *is_apple;
	target->loop_to = loop_to;
	target->suffix = INVALID_LINK;

	if (!is_valid) RETURN_TARGET;

	/* —— `lstat` Target Path ————————————————————————————————— */

	struct stat targ_stat = {0};
	// when statting the file, use the absolute target path - we won't be able to guarantee the information otherwise
	if (lstat(targ_abspath, &targ_stat) == -1) RETURN_TARGET;

	// as opposed to `is_dir`, which depends on the `LINKS_AS_DIRS()` option, `target_is_dir` is based only on `stat`
	const bool target_is_dir = S_ISDIR(targ_stat.st_mode);

	target->mount  = getMountPoint(targ_abspath, target_is_dir);
	target->colour = setFileColour(target->abspath, targ_stat.st_mode, target->mount, &targ_stat);
	target->suffix = getTypeSuffix(targ_stat.st_mode);
	target->is_hln = (!target_is_dir) && (targ_stat.st_nlink > 1);

	// if any of the files encountered while recursing (usually the last one) is a directory,
	//	then set `pFS->is_dir` to `true`
	*is_dir |= target_is_dir & LINKS_AS_DIRS();

	/* —— Verify Recursion ———————————————————————————————————— */

	// if link recursion is turned off, or we found a loop
	if (!LINKS_TO_LINKS() || loop_to != -1) RETURN_TARGET;

	// or we've reached the link recursion limit
	//	note that `MAX_LINKS` is usually equal to `MAXSYMLINKS`
	if (depth >= MAX_LINKS()) {
		target->targ_err = (error_t)ELOOP;
		RETURN_TARGET;
	}

	/* —— Recurse ————————————————————————————————————————————— */

	bool r_is_apple = false;

	/// @todo pass `target->target` by reference, so it can be set in the called function
	///			the function would then return `target`, allowing the implementation of tail call optimisation
	target->target = getLink_internal(
		&target->targ_err, &r_is_apple, is_dir, link_paths,
		targ_stat.st_mode, targ_stat.st_flags, /*parent*/ NULL, targ_abspath, depth + 1
	);

	/* —— Return —————————————————————————————————————————————— */

	RETURN_TARGET;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ── ── getLink() ── ────────────────────────────────────────────────────────────────────────────────────────────── */

TargetInfo *getLink(FileStat *const pFS) {

	/* —— Get Main Link Object ———————————————————————————————— */

	bool is_apple = false;
	error_t targ_err = ( errno = 0 );
	const flag_t flags = pFS->s ? pFS->s->st_flags : 0;
	const char **link_paths = ecalloc(MAX_LINKS() + 1, sizeof(char *));

	link_paths[0] = pFS->abspath;

	TargetInfo *const target = getLink_internal(
		&targ_err, &is_apple, &pFS->is_dir, link_paths,
		pFS->mode, flags, pFS->parent, pFS->abspath, /*depth*/ 1
	);

	if (pFS->f != NULL) pFS->f->targ_err = targ_err;

	/* —— Return —————————————————————————————————————————————— */

	efree(link_paths);
	return target;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
