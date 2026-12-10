/// @file graphics/colour-files.c

#include <stdio.h>
#include <string.h>

#include "options/options.h"
#include "model/stat-model.h"
#include "features/features.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static const char *const ALL_COMPRESSED_EXTS[] = {
	"7z"  ,	"arj"  , "crate" , "dz"	 , "jar" , "lzh"  ,	"rpm" ,	"tar"  , "tlz"	, "udeb" , "z"	 ,
	"ace" ,	"bz"   , "deb"	 , "ear" , "lha" , "lzma" ,	"rz"  ,	"taz"  , "txz"	, "war"	 , "zip" ,
	"alz" ,	"bz2"  , "dmg"	 , "egg" , "lrz" , "lzo"  ,	"sar" ,	"tbz"  , "tz"	, "whl"	 , "zoo" ,
	"apk" ,	"cab"  , "drpm"	 , "esd" , "lz"	 , "pyz"  ,	"swm" ,	"tbz2" , "tzo"	, "wim"	 , "zst" ,
	"arc" ,	"cpio" , "dwm"	 , "gz"	 , "lz4" , "rar"  ,	"t7z" ,	"tgz"  , "tzst"	, "xz"	 ,
};
static const char *const ALL_IMAGE_FILE_EXTS[] = {
	"avif" , "em"	, "jpg"	  ,	"mjpg" , "pcx" , "ppm"	, "tga"	 , "webm" ,	"xcf" ,
	"bmp"  , "gif"	, "jxl"	  ,	"mng"  , "pgm" , "svg"	, "tif"	 , "webp" ,	"xpm" ,
	"cgm"  , "jpeg"	, "mjpeg" ,	"pbm"  , "png" , "svgz"	, "tiff" , "xbm"  ,	"xwd" ,
};
static const char *const ALL_VIDEO_FILE_EXTS[] = {
	"asf" ,	"dl"  ,	"fli" ,	"gl"  ,	"m4v" ,	"mov" ,	"mp4v" , "mpg" , "ogm" , "qt" ,	"rmvb" , "wmv" ,
	"avi" ,	"flc" ,	"flv" ,	"m2v" ,	"mkv" ,	"mp4" ,	"mpeg" , "nuv" , "ogv" , "rm" ,	"vob"  , "yuv" ,
};
static const char *const ALL_AUDIO_UNCM_EXTS[] = { "au"	, "flac", "m4a", "mid",	"midi",	"mka", "wav" , "xsp"		};
static const char *const ALL_AUDIO_COMP_EXTS[] = { "aac", "mp3"	, "mpc", "oga",	"ogg" ,	"ogx", "opus", "ra", "spx"	};
static const char *const ALL_TMP_BACKUP_EXTS[] = {
	"bak"		 , "dpkg-dist" , "dpkg-old"	, "old"	 , "part" ,	"rpmnew"  ,	"rpmsave" ,	"tmp"	   , "ucf-new" ,
	"crdownload" , "dpkg-new"  , "dpkg-tmp"	, "orig" , "rej"  ,	"rpmorig" ,	"swp"	  ,	"ucf-dist" , "ucf-old" ,
};

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define	GET_SETUID_COL(mode) (((mode) & S_IXUSR) ? FC_SUID_X : FC_SUID_N) /* \e[41m / \e[101m */
#define	GET_SETGID_COL(mode) (((mode) & S_IXGRP) ? FC_SGID_X : FC_SGID_N) /* \e[45m / \e[105m */
#define	GET_STICKY_COL(mode) (((mode) & S_IXOTH) ? FC_STIC_X : FC_STIC_N) /* \e[44m / \e[104m */

#define GET_ARR_LEN(array) (int)(sizeof(array) / sizeof((array)[0]))

#define CHECK_EXTENSION_TYPE(type) \
	if (strInArr(extension, ALL_##type##_EXTS, GET_ARR_LEN(ALL_##type##_EXTS))) { \
		return FC_##type; \
	}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// called from:
//	- `print_suff()` @ `output/print-file.c`
//	- `print_name()` @ `features/path/path.c`
bool doDimFile(const FileStat *const pFS) {
	if (!DO_DIM_HIDDEN()					  ) return false; // don't dim files when the `--no-dim` option is set
	if (pFS->parent == NULL					  ) return false; // never dim files at level 0 (passed from the cmd line)
	if (pFS->s && pFS->s->st_flags & UF_HIDDEN) return true	; // dim files with the `UF_HIDDEN` flag
	if (pFS->name[0] == '.'					  ) return true	; // dim dotfiles (files that start w/ `.`)
	/*else*/									return false;
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline bool strInArr(const char *const string, const char *const array[], const int arr_len) {
	for (int i = 0; i < arr_len; i++) {
		if (strcmp(array[i], string) == 0) return true;
	}
	return false;
}

/* ── ── setFileColour() ── ──────────────────────────────────────────────────────────────────────────────────────── */

FileColour setFileColour(const char *const name, const mode_t mode,
	const MountInfo *const mount, const struct stat *const pstat
) {

	/* —— Flags ————————————————————————————————————————————————— */

	// dataless files have the highest priority, so if the file is dataless, colour it and return immediately
	if (pstat != NULL && pstat->st_flags & SF_DATALESS) return FC_DATALESS; // \e[47m

	/* —— Type —————————————————————————————————————————————————— */

	// colour the file based on its type - filetype has the next highest priority after dataless
	switch (mode & TYPE_MASK) {
		case S_IFREG: break				 ; // regular file - keep parsing
		case S_IFIFO: return FC_PIPE	 ; // named pipe	\e[033m
		case S_IFCHR: return FC_CHR_DEV	 ; // char device	\e[043m
		case S_IFBLK: return FC_BLK_DEV	 ; // block device	\e[046m
		case S_IFLNK: return FC_SYMLINK	 ; // symbolic link	\e[035m
		case S_IFSOC: return FC_SOCKET	 ; // socket		\e[032m
		case S_IFWHT: return FC_WHITEOUT ; // whiteout		\e[107m

		/* —— Permissions ——————————————————————————————————————— */

		case S_IFDIR: { // directory
			if (mount != NULL )	return FC_MOUNT;			 // mount point				\e[34m
			if (mode & S_ISVTX)	return GET_STICKY_COL(mode); // dir w/ sticky bit set	\e[44m / \e[104m
			if (mode & S_IWOTH)	return FC_OW_DIR;			 // other-writeable dir		\e[42m
			/*else*/			return FC_DIRECT;			 // regular directory		\e[36m
		}
	}

	// colour the file based on the suid/sgid bits
	// note: directories with the suid/sgid bit are intentionally not coloured by these suid/sgid colours
	if (mode & S_ISUID	) return GET_SETUID_COL(mode); // file w/ suid bit set	\e[41m / \e[101m
	if (mode & S_ISGID	) return GET_SETGID_COL(mode); // file w/ sgid bit set	\e[45m / \e[105m
	if (mode & EXEC_MASK) return FC_EXEC;			   // executable file		\e[31m

	/* —— Specific Filenames ———————————————————————————————————— */

	if (name == NULL) return FC_REGULAR; // regular file - error \e[37m

	// if a file ends with a `~` or `#`, then it's a temporary file
	const size_t name_len = strlen(name);
	if (name[name_len] == '~' || name[name_len] == '#') return FC_TMP_BACKUP; // ›B68558

	/* —— Extensions ———————————————————————————————————————————— */

	const char *extension = strrchr(name, '.');
	// don't try and colour files whose names start with a `.`, or which don't have an extension
	if (extension == name || extension == NULL) return FC_REGULAR; // regular file - no extension \e[37m

	extension++; // ignore the leading `.`

	CHECK_EXTENSION_TYPE(COMPRESSED); // ›B68558
	CHECK_EXTENSION_TYPE(IMAGE_FILE); // \e[095m
	CHECK_EXTENSION_TYPE(VIDEO_FILE); // \e[091m
	CHECK_EXTENSION_TYPE(AUDIO_UNCM); // ›6ADAD8
	CHECK_EXTENSION_TYPE(AUDIO_COMP); // \e[092m
	CHECK_EXTENSION_TYPE(TMP_BACKUP); // \e[090m

	return FC_REGULAR; // regular file - no matching extension \e[37m
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// spell:ignoreRegexp /(?<=\s)"[^"\s]+?"(?=\s|$)/g
