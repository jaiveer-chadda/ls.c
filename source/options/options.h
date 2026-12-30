/// @file options/options.h

#ifndef OPTIONS_INITIALIASED
#define OPTIONS_INITIALIASED

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#include "model/stat-model.h"

bool doColourAuto(void);
void usage(const int exit_code);
int	 setOptions(const int argc, char *const *const argv);

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/* Short Flags
/‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾

Note:
I may change many of these short flags later, since, for quite a few of them,
I've just assigned flags to them cos there was one available - not cos I want it to stay that way

————————————————————————————————————————————————————————

-_							-/	DO_ABS
-,							-%
-:							-+	LIST_ACLS
-.	DO_DIM_HIDDEN			-=
-@	LIST_XATS				-~	ABBR_PATHS

-A	DO_DOTFILES				-a	[ reserved for --all ]
-B							-b
-C	SORT_CASE_SENSIT		-c	DO_CLEAR
-D	SORT_DIRS_FIRST			-d	DIRS_ONLY
-E	do_mode_str				-e	do_mode
-F	do_flag_str				-f	do_flags
-G	do_grp_name				-g	do_gid
-H	DO_HEADER				-h
-I	do_icon					-i	do_inum
-J							-j
-K							-k	do_link_to
-L	DEPTH					-l	[ reserved for --long ]
-M	DO_MOUNTDEV				-m	DO_DEVNO_MAJMIN
-N	do_dev_no				-n	do_nlink
-O	DO_MOUNT_OWNER			-o
-P	do_suffix				-p	DO_PATH
-Q							-q
-R	DIRS_AS_FILES			-r	DO_REVERSE_SORT
-S	DO_SORT_INPUTS			-s	SORT_BY
-T	do_time_str				-t	do_time
-U	do_usr_name				-u	do_uid
-V	VERTICAL_LINKS			-v
-W							-w
-X	DO_FIRMLINKS			-x
-Y							-y
-Z	do_size_str				-z	do_size
*/

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define NSF '\0' /** No short flag. */

#define BINARY_OPTIONS_TABLE \
   /*┌──────────────────┬───────┬───────┬───────┬───────┬───────────────────────────────────────────┐*/	\
   /*│ option name		│default│ is	│ set	│ short	│ long flags								│*/	\
   /*│					│ value	│ field	│ --all │ flag	│											│*/	\
   /*├──────────────────┼───────┼───────┼───────┼───────┼───────────────────────────────────────────┤*/	\
	X(DO_ABS			, false	, false	, false	, '/'	, "absolute-path"	, "abs-path", "abs"		)	\
	X(DO_PATH			, false	, false	, false	, 'p'	, "path"			, "full-path"			)	\
	X(DO_CLEAR			, false	, false	, true	, 'c'	, "clear"									)	\
	X(DO_HEADER			, false	, false	, true	, 'H'	, "header"			, "headers"				)	\
	X(DIRS_ONLY			, false	, false	, false	, 'd'	, "dirs"			, "dirs-only"			)	\
	X(ABBR_PATHS		, true	, false	, true	, '~'	, "abbr"			, "abbr-paths"			)	\
	X(DO_DOTFILES		, true	, false	, true	, 'A'	, "almost-all"								)	\
	X(DO_MOUNTDEV		, true	, false	, true	, 'M'	, "mount"			, "mounts"				)	\
	X(DO_FIRMLINKS		, true	, false	, true	, 'X'	, "firmlinks"		, "check-firmlinks"		)	\
	X(LINKS_AS_DIRS		, true	, false	, true	, NSF	, "links-as-dirs"							)	\
	X(DIRS_AS_FILES		, false	, false	, false	, 'R'	, "dirs-as-files"	, "no-recurse-dirs"		)	\
	X(DO_DIM_HIDDEN		, true	, false	, true	, '.'	, "dim-hidden"		, "dim"					)	\
	X(LINKS_TO_LINKS	, true	, false	, true	, NSF	, "links-to-links"	, "recurse-links"		)	\
	X(DO_MOUNT_OWNER	, true	, false	, true	, 'O'	, "mount-owner"								)	\
	X(DO_SORT_INPUTS	, false	, false	, true	, 'S'	, "sort-input"		, "sort-inputs"			)	\
	X(VERTICAL_LINKS	, false	, false	, false	, 'V'	, "vertical-links"	, "list-links"			)	\
	X(DO_DEVNO_MAJMIN	, true	, false	, true	, 'm'	, "devno-majmin"	, "majmin-devno"		)	\
	X(DO_REVERSE_SORT	, false	, false	, false	, 'r'	, "reverse"			, "rev"					)	\
	X(SORT_DIRS_FIRST	, true	, false	, true	, 'D'	, "dirs-first"		, "sort-dirs-first"		)	\
	X(SORT_CASE_SENSIT	, false	, false	, false	, 'C'	, "sort-case-sensitive"						)	\
   /*├ ─ ─ ─ ─ ─ ─ ─ ─ ─┼ ─ ─ ─ ┼ ─ ─ ─ ┼ ─ ─ ─ ┼ ─ ─ ─ ┼ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ┤*/	\
	X(LIST_ACLS			, false	, false	, true	, '+'	, "list-xattrs"		, "xattr"	, "xattrs"	)	\
   /*├ ─ ─ ─ ─ ─ ─ ─ ─ ─┼ ─ ─ ─ ┼ ─ ─ ─ ┼ ─ ─ ─ ┼ ─ ─ ─ ┼ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ─ ┤*/	\
	X(LIST_XATS			, false	, false	, true	, '@'	, "list-xattrs"		, "xattr"	, "xattrs"	)	\
	X(XAT_DO_COMP		, false	, false	, true	, NSF	, "xattr-comp"		, "xattr-compression"	)	\
	X(XAT_STR_LEN		, true	, false	, true	, NSF	, "xattr-strlen"							)	\
	X(XAT_INDENT_GUIDES	, false	, false	, false	, NSF	, "xattr-indent-guides"						)	\
   /*├──────────────────┼───────┼───────┼───────┼───────┼───────────────────────────────────────────┤*/	\
	X(do_icon			, true	, true	, true	, 'I'	, "icon"			, "icons"				)	\
	X(do_suffix			, true	, true	, true	, 'P'	, "suffix"			, "mark-type"			)	\
	X(do_link_to		, true	, true	, true	, 'k'	, "link-to"			, "symlinks"			)	\
	X(do_nlink			, true	, true	, true	, 'n'	, "nlink"									)	\
	X(do_dev_no			, false	, true	, true	, 'N'	, "dev-no"			, "device-number"		)	\
	X(do_inum			, false	, true	, true	, 'i'	, "inode"			, "ino"		, "inum"	)	\
	X(do_flags			, false	, true	, true	, 'f'	, "flags"									)	\
	X(do_flag_str		, true	, true	, true	, 'F'	, "flag-str"		, "flags-str"			)	\
	X(do_mode			, false	, true	, true	, 'e'	, "mode"									)	\
	X(do_mode_str		, true	, true	, true	, 'E'	, "mode-str"								)	\
	X(do_size			, false	, true	, true	, 'z'	, "size"									)	\
	X(do_size_str		, true	, true	, true	, 'Z'	, "size-str"								)	\
	X(do_uid			, false	, true	, true	, 'u'	, "uid"										)	\
	X(do_usr_name		, true	, true	, true	, 'U'	, "uid-str"			, "usr-name", "user"	)	\
	X(do_gid			, false	, true	, true	, 'g'	, "gid"										)	\
	X(do_grp_name		, true	, true	, true	, 'G'	, "gid-str"			, "grp-name", "group"	)	\
	X(do_git_info		, false	, true	, true	, NSF	, "git"				, "git-status"			)	\
   /*├──────────────────┼───────┼───────┼───────┼───────┼───────────────────────────────────────────┤*/	\
	X(do_time			, false	, true	, true	, 't'	, "time"									)	\
	X(do_time_str		, true	, true	, true	, 'T'	, "time-str"								)	\
   /*├──────────────────┼───────┼───────┼───────┼───────┼───────────────────────────────────────────┤*/	\
	X(do_atime			, false	, true	, false	, NSF	, "atime"									)	\
	X(do_mtime			, true	, true	, true	, NSF	, "mtime"									)	\
	X(do_ctime			, false	, true	, false	, NSF	, "ctime"									)	\
	X(do_btime			, false	, true	, false	, NSF	, "btime"									)	\
   /*└──────────────────┴───────┴───────┴───────┴───────┴───────────────────────────────────────────┘*/
/**/

// options with arguments
// ‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾
// declare the argument-option functions
#define SORT_BY_CHR_FLAG 's'
#define DEPTH_CHR_FLAG	 'L'
//								   default		│ short	│ long					│ options
//								  ──────────────┼───────┼───────────────────────┼──────────────────────────
const char *ICONFIG_PATH(void); // NULL			│ NSF	│ "iconfig-path", ...	│ [any]
SortByField SORT_BY		(void);	// name			│ 's'	│ "sort"  "sort-by"		│ [see `SortByField`]
FlagType FLAG_TYPE		(void); // FT_SHRT		│ NSF	│ "flags"				│ "raw", "long", "short", "tiny"
uint8_t	PLIST_TABSIZE	(void);	// 4			│ NSF	│ "tabsize"				│ 0 -> UINT8_MAX
uint8_t MAX_LINKS		(void);	// MAXSYMLINKS	│ NSF	│ "max-links"			│ 1 -> MAXSYMLINKS
uint8_t O__DEPTH		(void);	// 1			│ 'L'	│ "depth", "level"		│ 0 -> 16
bool DO_COLOUR			(void);	// auto			│ NSF	│ "color", "colour"		│ "", "always", "never"

#define MAX_DEPTH O__DEPTH()

// note: the long options `--all` and `--all-fields` are also in use,
//		  as well as all previous long options, with `--do-` and `--no-` prefixed to them

/* ————————————————————————————————————————————— */

/// The time used for sorting, if the `--sort-by=time` option is given
TimeType SORT_TIME(void);

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// define the enum of all binary options
#define X(name, ...) BO_##name,
	typedef enum binoptidx_t { BINARY_OPTIONS_TABLE BINOPT_COUNT } binoptidx_t;
#undef X

/**
 * @struct binopt_t
 */
typedef struct binopt_t {
	char long_flags[MAX_OPT_FLAG_NUM][MAX_OPT_FLAG_LEN]; // 60 ⨉ 1
	char short_flag; // 1
	bool value, is_field, set_all; // 3 ⨉ 1
} binopt_t; // 64 + 0 pad = 64 B

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// declare each of the binary option functions
#define X(name, ...) bool name(void);
	BINARY_OPTIONS_TABLE
#undef X

bool do_time_t(TimeType type);

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !OPTIONS_INITIALIASED */
