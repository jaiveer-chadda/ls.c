/// @file features/mount/mount.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mount.h>

#include "malloc.h"
#include "options/options.h"
#include "features/features.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

const MountInfo *getMountPoint(const char *const path, const bool is_dir) {
	// this prevents us accidentally calling `realpath` on a dir, which would
	if (!is_dir || !DO_MOUNTDEV()) return NULL;

	// resolve the target path to a clean absolute path
	path_t abs_path;
	if (realpath(path, abs_path) == NULL) return NULL;

	// get filesystem stats for the path
	struct statfs mt_stat;
	if (statfs(abs_path, &mt_stat) != 0) return NULL;

	// compare the requested absolute path to the filesystem's mount location
	// if the mount location _is_ the path, then the file's a mount point
	if (strcmp(abs_path, mt_stat.f_mntonname) != 0) return NULL;

	MountInfo *const mt_info = ecalloc(1, sizeof(MountInfo)); /* [alloc:mount-info] - freed in `print_mount` */

	mt_info->flags = mt_stat.f_flags;
	mt_info->owneruid = mt_stat.f_owner;

	strncpy(mt_info->typename, mt_stat.f_fstypename	, sizeof(mttyp_t));
	strncpy(mt_info->fromname, mt_stat.f_mntfromname, sizeof(path_t	));

	return mt_info;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void print_mount(const MountInfo *const mount, size_t *const line_len) {
	if (mount == NULL || !DO_MOUNTDEV()) return;

	const char
		*const punct_ansi	 = getcol(PUNCT),
		*const mt_from_ansi	 = getcol(MT_FROM_COLOUR),
		*const mt_type_ansi	 = getcol(MT_TYPE_COLOUR),

		*const username		 = DO_MOUNT_OWNER() ? getUser(mount->owneruid, false) : NULL,
		*const username_ansi = DO_MOUNT_OWNER() ? getcol(get_usr_colour(mount->owneruid, username)) : NULL;

	// `[source (type)]`
	printf(" %s[%s%s"" %s(%s%s%s)]%s",
		punct_ansi, mt_from_ansi, mount->fromname,
		punct_ansi, mt_type_ansi, mount->typename,
		punct_ansi, DO_MOUNT_OWNER() || !DO_COLOUR() ? "" : RESET
	);

	// the `strlen`s here are the only place in the program
	// where we need to know the lengths of the `fromname` or `typename`s
	*line_len += STRLEN(" [ ()]") + strlen(mount->fromname) + strlen(mount->typename);

	// `[owner]`
	if (DO_MOUNT_OWNER()) {
		printf(" [%s%s%s]%s", username_ansi, username, punct_ansi, IFCOLOUR(RESET));
		// we could technically get the length of the username from `getUser`, but that would mean a pretty
		//	hefty refactor, and since `username` is usually pretty short, this shouldn't be that bad
		*line_len += STRLEN(" []") + strlen(username);

		efree((void*)username); /* [free:mount-username] - alloced in `getUser` */
	}

	setActive(RESET_ALL);
	efree((void*)mount); /* [free:mount-info] - alloced in `getMountPoint` */
}
