/// @file parsing/parse-file.c

#include <string.h>

#include "malloc.h"
#include "debugging.h"

#include "parse-file.h"
#include "icons/icons.h"
#include "model/types.h"
#include "form/formatting.h"
#include "options/options.h"
#include "features/features.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define A_TIME_SPEC st_atimespec
#define M_TIME_SPEC st_mtimespec
#define C_TIME_SPEC st_ctimespec
#define B_TIME_SPEC st_btimespec

#define SPEC(chr) chr##_SPEC

#define parseTime_t(type) do {				\
	if (do_time_t((type))) {				\
		size_t b_writ = 0;					\
		pfsf->times[(type)] = parseTime(	\
			emalloc(sizeof(TimeInfo)), /* [alloc:time-info] - freed in `printFields` */ \
			(pstat->SPEC(type).tv_sec),		\
			&b_writ							\
		);									\
		setLen(timeFieldStr(type), b_writ);	\
	}										\
} while (0)

#define getAllTimes() do { \
	parseTime_t(A_TIME); parseTime_t(M_TIME); parseTime_t(C_TIME); parseTime_t(B_TIME); \
} while (0)

/* ——————————————————————————————————————————————————————————————— */

#define	 DO_TIME() ((bool)(do_time_str() || do_time()))
#define	 DO_USER() ((bool)(do_usr_name() || do_uid ()))
#define	DO_GROUP() ((bool)(do_grp_name() || do_gid ()))

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/**
 * @fn parseFile
 * @brief Convert the information in `FileStat` from raw data into formatted, displayable output.
 *
 * @param pfile[in/out] A pointer to a `FileStat` object, where the information for a given file is stored.
 */
void parseFile(FileStat *const pfile) {
	assert(isValidFS(pfile), "all NULL and invalid objects should have been filtered out by now");

	const struct stat *const pstat = pfile->s;
	FileStatFields	  *const pfsf  = pfile->f;

	#define XOR ==

	// there should never be a case in which the stat object has been initialised, and the FSF object hasn't, &vv
	assert((pstat == NULL) XOR (pfsf == NULL), "either both `pstat` and `pfsf` are initialised, or neither are");

	// if the processing step was able to get the `dirent` object of the file, but wasn't able to `stat` it,
	//	then we don't have any more information to get from the file, so just return
	const bool is_incomplete = (pstat == NULL) /* && (pfsf == NULL) */;

	/* ————————————————————————————————————————————————————————— */

	// if the path has a parent, then we don't want to analyse it for its display path.
	//	we only want the most root-level files
	if (pfile->parent == NULL) {
		// calculate the name len if we don't already have it, since we're gonna need it for `getDisplayPath`
		if (pfile->name_len <= 0) pfile->name_len = strlen(pfile->name);
		// then make sure that the path is initialised, so `getPathLen` can work correctly
		pfile->path = getPath(pfile);
	}

	// `FileStat::mode` and `FileStat::inum` are the two fields which are filled by both `dirent` and `stat`
	if (!is_incomplete) {
		// move the inode and mode fields from the `stat` object into the main `FileStat` object
		// this is just to make sure everything's always in the same place - makes it easier to get later

		// `mode` is always transferred over, since its needed to parse other fields
		pfile->mode = pstat->st_mode;
		// however, `inum` is being transferred conditionally, since its only use is to be printed
		if (do_inum()) processInum(( pfile->inum = pstat->st_ino ));
	}

	// make sure to keep calculating the maximum name length
	setLen(FI_name, pfile->name_len);

	if (do_suffix()) pfile->suffix = getTypeSuffix(pfile->mode);

	// check if the file has an access control list ("+") or if it has any extended attributes ("@")
	if (do_mode_str() || LIST_ACLS()) pfile->acl =	 checkACL(pfile->path);
	if (do_mode_str() || LIST_XATS()) pfile->xat = checkXattr(pfile->path);

	if (do_mode_str()) {
		getMode(pfile->mode_str, pfile->mode); // find the basic mode string ("drwxr-xr-x")
		setLen(FI_xat_acl, (pfile->acl != NULL) + (pfile->xat != NULL));
	}

	// calculate the lengths of the `inode` and `mode` fields (if they're being displayed)
	checkLengths(pfile, CHECK_BASIC_LENS);

	if (is_incomplete) {
		if (do_inum()) processInum(pfile->inum);
		if (do_icon()) pfile->icon = getIcon(pfile);
		if (DO_COLOUR()) pfile->file_col = setFileColour(pfile->name, pfile->mode, NULL, NULL);

		return;
	}

	/* ————————————————————————————————————————————————————————— */

	// get all field info
	if (DO_MOUNTDEV()) pfsf->mount		= getMountPoint(pfile->path, S_ISDIR(pfile->mode));
	if (do_link_to ()) pfsf->target		= getLink(pfile);
	if (DO_USER	   ()) pfsf->usr_name	= getUser(pstat->st_uid, true);
	if (DO_GROUP   ()) pfsf->grp_name	= getGroup(pstat->st_gid);
	if (do_size_str()) pfsf->size_str	= parseSize(&pfsf->size_unit, pstat->st_size, pstat->st_rdev);
	if (do_flag_str()) pfsf->flag_str	= parseFlags(pfile);
	if (do_git_info()) pfsf->git		= getGitInfo(pfile);
	if (DO_TIME	   ())					  getAllTimes();

	// get the graphical info last
	if (do_icon	   ()) pfile->icon		= getIcon(pfile);
	if (DO_COLOUR  ()) pfile->file_col	= setFileColour(pfile->name, pfile->mode, pfsf->mount, pstat);

	// calculate the lengths of all numerical (i.e., non-string) fields
	checkLengths(pfile, CHECK_ALL_LENS);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// spell:ignore pfsf
