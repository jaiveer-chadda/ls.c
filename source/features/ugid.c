/// @file features/ugid/ugid.c

#include <pwd.h>
#include <grp.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "malloc.h"
#include "debugging.h"
#include "model/types.h"
#include "form/formatting.h"
#include "options/options.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static_assert(sizeof(uid_t) == sizeof(gid_t), "`typedef uid_t ugid_t` should be equivalent to `typedef gid_t ugid_t`");

typedef uid_t ugid_t;

#define ROOT_USR_UID ((uid_t)0)
#define ROOT_GRP_GID ((gid_t)0)

#define INVALID_UGID ((ugid_t)(-1))

#define PFS_FS_ASSERT() \
	assert(!((pFS->f == NULL) ^ (pFS->s == NULL)), "either neither `pFS->f` or `pFS->s` are `NULL`, or both are");

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/// Just a small wrapper function which caches the uid of the user running this program.
uid_t get_user_uid(void) {
	static uid_t user_uid;
	static bool did_init = false;

	if (!did_init) {
		user_uid = getuid();
		did_init = true;
	}
	return user_uid;
}

/* ——————————————————————————————————————————————————————————————— */

const struct passwd *get_user_pw(void) {
	// note: if `getpwuid` fails, each subsequent call will try again
	static const struct passwd *user_pw = NULL;
	return user_pw ? user_pw : ( user_pw = getpwuid(get_user_uid()) );
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

char *getUser(const uid_t uid, const bool do_set_len) {
	const struct passwd *pw = getpwuid(uid);
	if (pw == NULL) return (char*)NULL;

	const size_t strsize = strlen(pw->pw_name) + 1;
	if (do_set_len) setLen(FI_usr_name, strsize - 1);

	return memcpy(emalloc(strsize), pw->pw_name, strsize);	/* [alloc:username]		  - freed in `printFields` */
	/**/													/* [alloc:mount-username] - freed in `print_mount` */
}

char *getGroup(const gid_t gid) {
	const struct group *grp = getgrgid(gid);
	if (grp == NULL) return (char*)NULL;

	const size_t strsize = strlen(grp->gr_name) + 1;
	setLen(FI_grp_name, strsize - 1);

	return memcpy(emalloc(strsize), grp->gr_name, strsize); /* [alloc:groupname] - freed in `printFields` */
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/// @todo add a caching system for each of the users / groups
///		cos if we know a user is in a group, we don't need to check again

// the `getgrnam` function ends up misaligning the memory, which throws a runtime warning,
//	but it shouldn't be an issue on macOS
__attribute__((no_sanitize("alignment")))
static inline bool is_user_in_group(
	const gid_t user_gid, const ugidstr usr_name,
	const gid_t file_gid, const ugidstr grp_name
) {
	if (user_gid == file_gid) return true;

	const struct group *const grp = getgrnam(grp_name);
	if (grp == NULL) return false;

	for (int i = 0; grp->gr_mem[i] != NULL; i++) {
		if (strcmp(grp->gr_mem[i], usr_name) == 0) return true;
	}
	return false;
}

/* ———————————————————————————————————————————————————————— */

Colour get_usr_colour(const uid_t uid, const char *const usrname) {
	if (uid == ROOT_USR_UID  )	return USR_ROOT_COL	;
	if (uid == get_user_uid())	return USR_YOU_COL	;
	/**/						return USR_OTHER_COL;
	(void)usrname;
}

static inline Colour get_grp_colour(const uid_t gid, const char *const grpname) {
	const struct passwd *const pw = get_user_pw();

	const bool in_root_grp = gid == ROOT_GRP_GID;
	const bool in_user_grp = is_user_in_group(pw->pw_gid, pw->pw_name, gid, grpname);

	// note: if running as the root user, the program will consider `root` to be _you_
	if (in_user_grp) return GRP_YOU_COL	 ;
	if (in_root_grp) return GRP_ROOT_COL ;
	/**/			 return GRP_OTHER_COL;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline void print_ug_name(const char *const name, const FieldIdx field, const Colour colour, const bool valid) {
	printf("%s" "%-*s" "%ls",
		getcol(colour),
		getLen(field), valid ? name : INV_FILE_UG_NAME,
		FIELD_PAD
	);
}

/* ——————————————————————————————————————————————————————————————— */

#define PRINT_UG_NAME(ugid, usrgrp) do { \
	PFS_FS_ASSERT(); \
	const bool valid = pFS->f != NULL && pFS->f->usrgrp##_name != NULL; \
	\
	const char *const name	= valid ? pFS->f->usrgrp##_name							 : NULL ; \
	const Colour colour		= valid ? get_##usrgrp##_colour(pFS->s->st_##ugid, name) : PUNCT; \
	\
	print_ug_name(name, FI_##usrgrp##_name, colour, valid); \
} while (0)

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline void print_ugid(const ugid_t ugid, const FieldIdx field, const Colour colour, const bool valid) {
	const char *const FMT = (valid
		? "%s" "%*d" "%ls"
		: "%s" "%*c" "%ls"
	);
	printf(FMT,
		getcol(colour),
		getLen(field), valid ? ugid : INV_FILE_UGID_CHR,
		FIELD_PAD
	);
}

/* ——————————————————————————————————————————————————————————————— */

#define PRINT_UGID(ugid, usrgrp) do { \
	PFS_FS_ASSERT(); \
	const bool valid = pFS->f != NULL && pFS->f->usrgrp##_name != NULL; \
	\
	const char *const name	= valid ? pFS->f->usrgrp##_name							 : NULL;		 \
	const Colour colour		= valid ? get_##usrgrp##_colour(pFS->s->st_##ugid, name) : PUNCT;		 \
	const ugid_t ugid_		= valid ? pFS->s->st_##ugid								 : INVALID_UGID; \
	\
	print_ugid(ugid_, FI_##ugid, colour, valid); \
} while (0)

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void print_usr_name	(const FileStat *const pFS) { PRINT_UG_NAME	(uid, usr); }
void print_grp_name	(const FileStat *const pFS) { PRINT_UG_NAME	(gid, grp); }
void print_uid		(const FileStat *const pFS) { PRINT_UGID	(uid, usr); }
void print_gid		(const FileStat *const pFS) { PRINT_UGID	(gid, grp); }

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
