/// @file graphics/graphics.h

#ifndef GRAPHICS_INITIALIASED
#define GRAPHICS_INITIALIASED

#include "colour/colour-object.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/* —— —— Chars & Strings —— ————————————————————————————————————————————————— */

#define FIELD_PAD	L" " /** The spacing between each of the fields/columns listed.				  */
#define PRE_ICON_PAD " " /** The extra spacing that should be printed before the icon is printed. */
#define PRE_NAME_PAD " " /** The extra spacing that should be printed before the filename column. */

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#undef CSI
#undef END
#undef ANSI

/* —— Base ANSI Definitions ————————————————————————————————————————————————— */

#define CSI				"\033["		/** `\e[`		- Start a new ANSI escape sequence. */
#define CSIR			CSI ";"		/** `\e[;`		- Reset all ANSI highlighting, then start a new escape sequence. */
#define END				"m"			/** `m`			- End an ANSI escape sequence. */

#define	 ANSI(s)		CSI	 s END	/** `\e[...m`	- Define an ANSI escape sequence. */
#define ANSIR(s)		CSIR s END	/** `\e[;...m`	- Reset all highlighting, then define an escape sequence. */

#define NO_COLOUR		""			/** `""`		- Empty string. */
#define RESET			CSI END		/** `\e[m`		- Reset all ANSI highlighting. */

/* —— ANSI Non-Colour ——————————————————————————————————————————————————————— */

#define UNDER			"4"			// \e[04m
#define DIM				"2"			// \e[02m
#define NODIM			"22"		// \e[22m

/* —— tput screen controls —————————————————————————————————————————————————— */

#define RMAM			CSI "?7l"	/** Change the term settings so lines longer than the screen width don't wrap. */
#define SMAM			CSI "?7h"	/** Change the term settings so lines longer than the screen width do	 wrap. */

#define REDRAW_SCRN		CSI "2J"	/** Tell the terminal to redraw itself (effectively clearing the screen). */
#define CURSOR_HOME		CSI "H"		/** Move the cursor to position `(x=0,y=0)` in the terminal. */

#define CLEAR_SCREEN	CURSOR_HOME REDRAW_SCRN

/* —— RGB Definitions ——————————————————————————————————————————————————————— */

#define CSI_FG			CSI "3"		/** Begin an ANSI foreground highlight. */
#define CSI_BG			CSI "4"		/** Begin an ANSI background highlight. */

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/* —— [Internal] Filename Colour Definitions ——————————————————————————————————————————————————————————————————————— */

#define HL_REG			toColour( .style = 0				, .fg = 0		, .bg = 0		) // \e[037m
#define HL_DIR			toColour( .style = G_BOLD			, .fg = G_CYAN					) // \e[036m
#define HL_LINK			toColour( .style = 0				, .fg = G_MAGENTA				) // \e[035m
#define HL_EXEC			toColour( .style = 0				, .fg = G_RED					) // \e[031m
#define HL_PIPE			toColour( .style = 0				, .fg = G_YELLOW				) // \e[033m
#define HL_SOCKET		toColour( .style = 0				, .fg = G_GREEN					) // \e[032m
#define HL_MOUNT		toColour( .style = G_BOLD | G_UNDER	, .fg = G_BLUE					) // \e[034m \e[4m
#define HL_CHRDEV		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_YELLOW	) // \e[043m
#define HL_BLKDEV		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_CYAN	) // \e[046m
#define HL_OW_DIR		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_GREEN	) // \e[042m
#define HL_SUID_X		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_RED		) // \e[041m
#define HL_SUID_N		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_BRED	) // \e[101m
#define HL_SGID_X		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_MAGENTA	) // \e[045m
#define HL_SGID_N		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_BMAG	) // \e[105m
#define HL_STIC_X		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_BLUE	) // \e[044m
#define HL_STIC_N		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_BBLU	) // \e[104m
#define HL_DATALESS		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_WHITE	) // \e[047m
#define HL_WHITEOUT		toColour( .style = G_BOLD			, .fg = G_BLK , .bg = G_BWHT	) // \e[107m

#define HL_COMPRESSED	toColour( .style = 0				, .fg = 137						) // ›B68558
#define HL_IMAGE_FILE	toColour( .style = 0				, .fg = G_BRT_MAGENTA			) // \e[095m
#define HL_VIDEO_FILE	toColour( .style = 0				, .fg = G_BRT_RED				) // \e[091m
#define HL_AUDIO_UNCM	toColour( .style = 0				, .fg = 116						) // ›6ADAD8
#define HL_AUDIO_COMP	toColour( .style = 0				, .fg = G_BRT_GREEN				) // \e[092m
#define HL_TMP_BACKUP	toColour( .style = 0				, .fg = G_BRT_BLACK				) // \e[090m

#define HL_READ			toColour( .style = 0				, .fg = G_BRT_GREEN				) // \e[092m
#define HL_W_UG			toColour( .style = 0				, .fg = G_BRT_YELLOW			) // \e[093m
#define HL_W_OTH		toColour( .style = G_BOLD			, .fg = G_BLACK	, .bg = G_GREEN	) // \e[042m
#define HL_X_REG		toColour( .style = G_BOLD			, .fg = G_RED					) // \e[031m
#define HL_X_NRG		toColour( .style = 0				, .fg = G_BRT_RED				) // \e[091m

#define HL_WRT_EXE		toColour( .style = 0				, .fg = 173						) // ›E48256
#define HL_REA_EXE		toColour( .style = 0				, .fg = 180						) // ›DFAD81
#define HL_REA_WRT		toColour( .style = 0				, .fg = G_BRT_BLUE				) // \e[094m
#define HL_RWX_ALL		toColour( .style = 0				, .fg = G_BLUE					) // \e[034m

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/* —— General ——————————————————————————————————————————————————————————————— */

#define	   IFCOLOUR(str		 )	( DO_COLOUR() ?		 (str) : ""		)
#define	  IFECOLOUR(col, ncol)	( DO_COLOUR() ?		 (col) : (ncol)	)

#define	 ANSI_IFCOL(str		 )	( DO_COLOUR() ?  ANSI(str) : ""		)
#define ANSIR_IFCOL(str		 )	( DO_COLOUR() ? ANSIR(str) : ""		)
#define ANSI_IFECOL(col, ncol)	( DO_COLOUR() ?  ANSI(col) : (ncol)	)

#define RESET_IFCOL				IFCOLOUR(RESET)

/* —— Headers ——————————————————————————————————————————————————————————————— */

#define HEADER_COLOUR			toColour( .style = G_BOLD | G_UNDER, .fg = G_BBLU ) // \e[94m \e[4m \e[1m
#define HEADER_ANSI				ANSI_IFCOL( "1;4;94"							  ) // \e[94m \e[4m \e[1m

/* —— Empty Dirs / Errors ——————————————————————————————————————————————————— */

#define EMPTY_DIR_MSG			"empty"

#define EMPTY_DIR_BR_COL		toColour( .fg = G_WHT, .style = G_DIM	 ) // `\e[37m` `\e[2m`
#define EMPTY_DIR_COL			toColour( .fg = G_WHT					 ) // `\e[37m`

#define EMPTY_DIR_BR_ANSI		ANSI_IFCOL(/*.fg =*/"37"/*.style =*/";2" ) // `\e[37m` `\e[2m`
#define EMPTY_DIR_NB_ANSI		ANSI_IFCOL(				/*.style =*/ "2" ) // 		   `\e[2m`
#define EMPTY_DIR_ANSI			ANSI_IFCOL(				/*.style =*/"22" ) // `\e[37m`

/* —————————————————————————————————————— */

#define ERR_FILE_MSG			"error"

#define ERR_FILE_BR_COL			toColour( .fg = G_RED, .style = G_DIM	 ) // `\e[31m` `\e[2m`
#define ERR_FILE_COL			toColour( .fg = G_RED					 ) // `\e[31m`

#define ERR_FILE_BR_ANSI		ANSI_IFCOL(/*.fg =*/"31"/*.style =*/";2" ) // `\e[31m` `\e[2m`
#define ERR_FILE_NB_ANSI		ANSI_IFCOL(				/*.style =*/ "2" ) //		   `\e[2m`
#define ERR_FILE_ANSI			ANSI_IFCOL(				/*.style =*/"22" ) // `\e[31m`

/* —— Tree Drawing —————————————————————————————————————————————————————————— */

#define TREE_PAD				2
#define TREE_LV1_PAD			1

#define TREE_HORI				L"─" // `─` or `──`
#define TREE_VERT				L"│"
#define TREE_BRANCH				L"├"
#define TREE_CORNER				L"└" // `└` or `╰`

/* —————————————————————————————————————— */

// ├─  xx@ --> yyy@ --> zz@ ─╮
// │			╰◀────────────╯

#define PRE_LOOP_PAD			L" "

#define LOOP_HORI				L"─"
#define LOOP_ARROW				L"◀"

#define LOOP_TOP_RGT			PRE_LOOP_PAD L"╮"	// `L" ╮"` - or ` ╮` or ` ─╮`
#define LOOP_BOT_RGT			L"╯"
#define LOOP_BOT_LFT			L"╰" LOOP_ARROW		// `L"╰◀"` - or `L"╰" LOOP_HORI LOOP_ARROW` == `L"╰─◀"`

/* —————————————————————————————————————— */

#define STRLEN_(str) ((sizeof((str)) / sizeof((str)[0])) - 1)

_Static_assert(STRLEN_(LOOP_HORI) == 1, "`LOOP_HORI` must be a single character.");
_Static_assert(STRLEN_(LOOP_BOT_RGT) <= STRLEN_(LOOP_TOP_RGT),
	"LOOP_BOT_RGT must be shorter than, or equal in length to, LOOP_TOP_RGT.\n"
	"Otherwise, there won't be enough characters for the intermediate `LOOP_HORI`s to be printed."
);

#undef STRLEN_

/* —— Punctuation ——————————————————————————————————————————————————————————— */

#define PUNCT					toColour( .fg = G_BRT_BLACK ) // \e[090m
#define DARK_PUNCT				toColour( .fg = G_BLACK		) // \e[030m
#define LIGHT_PUNCT				toColour( .fg = 103			) // ›8787B2

#define PUNCT_ANSI				ANSI_IFCOL( "90" )			  // \e[090m

/* —— Escape Characters ————————————————————————————————————————————————————— */

#define ESC_CHAR_BASE			125											  // ›BD0060 / #BD0060

#define ESC_CHAR_FG_COLOUR		toColour( .fg = ESC_CHAR_BASE				) // ›BD0060
#define ESC_CHAR_BG_COLOUR		toColour( .bg = ESC_CHAR_BASE, .fg = G_WHT	) // #BD0060

/* —— Links ————————————————————————————————————————————————————————————————— */

#define SYMLINK_ARROW			L" --> " // L" -> "  /  L" --> "  /  L" ───▶ "  /  L" ──▶ "  /  L" ──▷ "  /  - - >
#define EACCES_ARROW			L" ~~> " // L" ~> "  /  L" —×→ "  /  L" ─✕─▶ "  /  L" ─✕▶ "  /  L" ─✕▷ "  /  — × →
#define APPLE_ARROW				L" ==> " // L" => "  /  L" —a→ "  /  L" ─a─▶ "  /  L" ─a▶ "  /  L" ─a▷ "  /  — a →

#define	  VALID_ARROW_COLOUR	PUNCT											// \e[90m
#define INVALID_ARROW_COLOUR	toColour( .fg = G_RED )							// \e[31m

#define LINK_ERR_MSG_COL		toColour( .fg = G_BRT_RED )						// \e[91m
#define LINK_ERR_PUNCT_COL		toColour( .fg = G_BRT_RED, .style = G_DIM )		// \e[91m \e[2m

#define LINK_PATH_COLOUR		toColour( .fg = G_BRT_CYAN )					// \e[96m
#define INVALID_LINK_COLOUR		toColour( .fg = G_BRT_WHITE, .style = G_DIM )	// ›7B7F8D

#define LINK_PATH_ANSI			ANSI_IFCOL( "96"	)							// \e[96m
#define INVALID_LINK_ANSI		ANSI_IFCOL( "2;97"	)							// ›7B7F8D

/* —— Inum/Devnum ——————————————————————————————————————————————————————————— */

#define INUM_COLOURS \
	toColour( .fg = 193 ), /* ›CDFFA5 */ \
	toColour( .fg = 157 ), /* ›95FFA6 */ \
	toColour( .fg = 115 ), /* ›6ADAAC */ \
	toColour( .fg = 116 ), /* ›6ADAD8 */ \
	toColour( .fg =  81 ), /* ›00DAFF */ \
	toColour( .fg =  37 ), /* ›00AFAD */ \
/**/

#define DEVNO_MAJ_COLOUR		toColour( .fg = 223		) // ›FFD5A9
#define DEVNO_COLOUR			toColour( .fg = 153		) // ›A4D9FF

#define DEVNO_MAJ_ANSI			ANSI_IFCOL( "38;5;223"	) // ›FFD5A9
#define DEVNO_ANSI				ANSI_IFCOL( "38;5;153"	) // ›A4D9FF

/* —— NLink ————————————————————————————————————————————————————————————————— */

#define LN_COL_DIR				toColour( .style = G_BOLD, .fg = G_BRT_CYAN	, .bg = 0		) // \e[096m \e[1m
#define LN_COL_DIR_EMPTY		toColour( .style = 0	 , .fg = G_CYAN		, .bg = 0		) // \e[036m
#define LN_COL_REG_1			toColour( .style = G_DIM , .fg = G_BRT_CYAN	, .bg = 0		) // \e[096m \e[2m
#define LN_COL_REG_MORE			toColour( .style = G_BOLD, .fg = G_BLACK	, .bg = G_BMAG	) // \e[105m \e[1m
#define LN_COL_OTHER			toColour( .style = G_BOLD, .fg = G_BLACK	, .bg = G_RED	) // \e[041m \e[1m

#define HARDLN_UNDERLINE		toColour( .style = G_HARDLINK				, .bg =	0		) // \e[21m	\e[95m
#define HARDLN_COLOUR_ANSI		"58;5;13"													  //		\e[95m

/* —— Mount Point ——————————————————————————————————————————————————————————— */

// [/dev/disk3s1s1 (apfs)]
#define MT_FROM_COLOUR			toColour( .fg = 182	 )	/** /dev/disk3s1s1	›DFADDA */
#define MT_TYPE_COLOUR			toColour( .fg = 146	 )	/** apfs			›AFAFDA */

#define MT_FROM_ANSI		 ANSIR_IFCOL( "38;5;182" )	/** /dev/disk3s1s1	›DFADDA */
#define MT_TYPE_ANSI		 ANSIR_IFCOL( "38;5;146" )	/** apfs			›AFAFDA */

/* —— Mode / Permissions ———————————————————————————————————————————————————— */

#define NO_PERM_CHAR			'-'						// `'.---------'`

#define XATTR_CHAR				'@'						// `'.rw-r--r--@'`
#define ACL_CHAR				'+'						// `'.rw-r--r--+'`

#define READ_BIT_CHAR			'r'						// `'.r--r--r--'`
#define WRIT_BIT_CHAR			'w'						// `'.-w--w--w-'`
#define EXEC_BIT_CHAR			'x'						// `'.--x--x--x'`

#define SUGI_N_BIT_CHAR			'S'						// `'.--S--S---'`
#define SUGI_X_BIT_CHAR			's'						// `'.--s--s---'`

#define STIC_N_BIT_CHAR			'T'						// `'.--------T'`
#define STIC_X_BIT_CHAR			't'						// `'.--------t'`

#define SUID_N_BIT_CHAR			SUGI_N_BIT_CHAR			// `'.--S------'`
#define SUID_X_BIT_CHAR			SUGI_X_BIT_CHAR			// `'.--s------'`

#define SGID_N_BIT_CHAR			SUGI_N_BIT_CHAR			// `'.----S----'`
#define SGID_X_BIT_CHAR			SUGI_X_BIT_CHAR			// `'.----s----'`

/* —— UID/GID ——————————————————————————————————————————————————————————————— */

#define INV_FILE_UG_NAME		"-"		/** The string to display if a file's user/group name couldn't be found. */
#define INV_FILE_UGID_CHR		'-'		/** The character to display if a file's uid/gid couldn't be found. */

/* —————————————————————————————————————— */

#define USR_INV_COL				PUNCT									// \e[090m
#define GRP_INV_COL				PUNCT									// \e[090m

#define USR_YOU_COL				toColour( .ST = G_BOLD,	.fg = 105	 )	// ›807DED
#define USR_ROOT_COL			toColour(				.fg = G_RED	 )	// \e[031m
#define USR_NONE_COL			toColour(				.fg = G_BBLK )	// \e[090m
#define USR_OTHER_COL			toColour(				.fg = G_YEL	 )	// \e[033m

#define GRP_YOU_COL				toColour(				.fg = G_BYEL )	// \e[093m
#define GRP_ROOT_COL			toColour(				.fg = G_BBLU )	// \e[094m
#define GRP_EONE_COL			toColour(				.fg = G_BGRN )	// \e[092m
#define GRP_OTHER_COL			toColour(				.fg = G_BRED )	// \e[091m

/* —— Flags ————————————————————————————————————————————————————————————————— */

#define NO_FLAG_STR				"-"		/** The string to display if the file doesn't have any flags. */
#define FLAG_SEP_CHR			','		/** The character to display between a file's flags. */

#define FLC_UF_NODUMP			toColour( .fg = G_BRT_GREEN		) // \e[92m
#define FLC_UF_IMMUTABLE		toColour( .fg = G_BRT_BLUE		) // \e[94m
#define FLC_UF_APPEND			toColour( .fg = G_BRT_YELLOW	) // \e[93m
#define FLC_UF_OPAQUE			toColour( .fg = G_BRT_WHITE		) // \e[97m
#define FLC_UF_COMPRESSED		toColour( .fg = G_BRT_MAGENTA	) // \e[95m
#define FLC_UF_TRACKED			toColour( .fg = G_BRT_RED		) // \e[91m
#define FLC_UF_DATAVAULT		toColour( .ST = G_BOLD | G_REV	) // \e[07m \e[1m
#define FLC_UF_HIDDEN			toColour( .ST = G_DIM			) // \e[02m

#define FLC_SF_ARCHIVED			toColour( .fg = G_GREEN			) // \e[32m
#define FLC_SF_IMMUTABLE		toColour( .fg = G_BLUE			) // \e[34m
#define FLC_SF_APPEND			toColour( .fg = G_YELLOW		) // \e[33m
#define FLC_SF_RESTRICTED		toColour( .fg = G_RED			) // \e[31m
#define FLC_SF_NOUNLINK			toColour( .fg = G_CYAN			) // \e[36m
#define FLC_SF_FIRMLINK			toColour( .fg = G_MAGENTA		) // \e[35m
#define FLC_SF_DATALESS			HL_DATALESS						  // \e[47m

/* —— XAttr ———————————————————————————————————————————————————————————————————————————————————————————————————————— */

// these are used for printing xattr strings

#define XAT_STR_COL_QUO			toColour( .fg = G_BRT_GREEN	 , .ST = G_DIM	) // \e[002m \e[92m
#define XAT_STR_COL_REG			toColour( .fg = G_BRT_GREEN					) // \e[092m
#define XAT_STR_COL_GEN			ESC_CHAR_FG_COLOUR							  // ›BD0060

#define XAT_STR_COL_NUL			toColour( .fg = G_BRT_WHITE					) // \e[007m
#define XAT_STR_COL_BEL			toColour( .fg = G_GREEN						) // \e[032m
#define XAT_STR_COL_NLS			toColour( .fg = G_YELLOW					) // \e[033m
#define XAT_STR_COL_SPC			toColour( .fg = G_BLUE						) // \e[034m
#define XAT_STR_COL_ESC			toColour( .fg = G_BRT_BLUE					) // \e[094m
#define XAT_STR_COL_DEL			toColour( .fg = G_MAGENTA					) // \e[035m
#define XAT_STR_COL_OCT			toColour( .fg = G_BRT_RED					) // \e[091m
#define XAT_STR_COL_HEX			toColour( .fg = G_BRT_MAGENTA				) // \e[095m

/* —————————————————————————————————————————————————————————————————————————— */

#define XAT_INDENT_COUNT		4
#define XAT_NAME_COL			toColour( .fg = 147		) // ›AFAFFF
#define XAT_FLAG_COL			toColour( .fg = 159		) // ›95FFFF

/* —————————————————————————————————————— */

#define PAREN_COL				toColour( .fg = G_BMAG	) // \e[095m
#define FLAG_COL				toColour( .fg = G_BBLU	) // \e[094m
#define UUID_COL				toColour( .fg = 225		) // ›FFD5FF

#define FLAG_SEP_STR			";"
#define UUID_SEP_CHR			'-'
#define MACL_SEP_STR			",\n"

/* —————————————————————————————————————— */

#define DEFAULT_TAG_COL			((int16_t)225)	// ›FFD5FF
#define EQUALS_SIGN_COL			((int16_t) 14)	// \e[096m
#define ESCAPE_SEQ_COL			((int16_t) 12)	// \e[094m

#define INDENT_GUIDE_CHAR		L'│'
#define PL_DATA_RPAD			2
#define PL_DATA_DEFAULT_LEN		120

/* —————————————————————————————————————— */

#define EQUALS_COL				toColour( .fg =	 14 ) // \e[096m
#define NUMBER_COL				toColour( .fg = 216 ) // ›FFAB81

/* —————————————————————————————————————— */

#define TIMEDIG_COL				toColour( .fg = G_BYEL ) // \e[93m
#define ISO_8601E_SEPCHR		L'T'

/* —— GitInfo —————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define GIT_STRING_NO_BRANCH	"-- - "
#define GIT_DEFAULT_STRING		"-- - -"

#define GIT_BRANCH_COLOUR_MAIN	toColour( .fg = G_NO_FG	 ) /* \e[37m */
#define GIT_BRANCH_COLOUR_OTHER	toColour( .fg = G_BMAG	 ) /* \e[95m */
#define GIT_BRANCH_TABLE \
	X( GBR_UNKNOWN	, '?',		toColour( .fg = G_BYEL ) ) /* \e[93m */ \
	X( GBR_AHEAD	, '>',		toColour( .fg = G_BBLU ) ) /* \e[94m */ \
	X( GBR_BEHIND	, '<',		toColour( .fg = G_BRED ) ) /* \e[95m */ \
	X( GBR_UPTODATE	, '|',		toColour( .fg = G_BGRN ) ) /* \e[92m */ \
	X( GBR_DIVERGED	, 'V',		toColour( .fg = G_RED  ) ) /* \e[31m */ \
/**/

#define X(name, chr, colour) name,
	typedef enum GitBranchStatus { GIT_BRANCH_TABLE GBR_COUNT } GitBranchStatus;
#undef X

const char	 git_branch_chars  [GBR_COUNT];
const Colour git_branch_colours[GBR_COUNT];

/* ——————————————————————————————————————————— */

typedef enum GitFileStatus {
	GFS_CURRENT		= '-',

	GFS_NEW			= 'N',
	GFS_MODIFIED	= 'M',
	GFS_DELETED		= 'D',
	GFS_RENAMED		= 'R',
	GFS_TYPECHANGE	= 'T',
	GFS_UNREADABLE	= '?',

	GFS_IGNORED		= 'I',
	GFS_CONFLICTED	= 'X',
} GitFileStatus;

#define GFS_COL_CURRENT			PUNCT								  // \e[090m

#define GFS_COL_NEW				toColour( .fg = G_BGRN				) // \e[092m
#define GFS_COL_MODIFIED		toColour( .fg = G_BYEL				) // \e[093m
#define GFS_COL_DELETED			toColour( .fg = G_BRED				) // \e[091m
#define GFS_COL_RENAMED			toColour( .fg = G_BMAG				) // \e[095m
#define GFS_COL_TYPECHANGE		toColour( .fg = G_BCYN				) // \e[096m

#define GFS_COL_UNREADABLE		toColour( .fg = G_YEL				) // \e[033m
#define GFS_COL_CONFLICTED		toColour( .fg = G_RED				) // \e[031m
#define GFS_COL_IGNORED			toColour( .fg = G_BWHT, .ST = G_DIM	) // ›7B7F8D

/* —— Filetypes ————————————————————————————————————————————————————————————— */

#define UNKNOWN_CHAR			'?'		// `'?r--r--r--'`
#define REGULAR_CHAR			'.'		// `'.rw-r--r--'`

#define DIR_CHAR				'd'		// `'drwxr-xr-x'`
#define SYMLINK_CHAR			'l'		// `'lrw-rw-r--'`
#define PIPE_CHAR				'|'		// `'|rw-------'`
#define SOCKET_CHAR				'='		// `'=r--r--r--'`
#define CHRDEV_CHAR				'c'		// `'crw-rw-rw-'`
#define BLKDEV_CHAR				'b'		// `'br--r-----'`
#define WHITEOUT_CHAR			'^'		// `'^rwxrwxrwx'`

#define DIR_SUFFIX				'/'		// `'/path/to/directory/'`
#define SYMLINK_SUFFIX			'@'		// `'/path/to/symlink@'`
#define CHRDEV_SUFFIX			'%'		// `'/path/to/char_dev%'`
#define BLKDEV_SUFFIX			'#'		// `'/path/to/block_dev#'`
#define EXEC_SUFFIX				'*'		// `'/path/to/executable*'`

#define INVALID_LINK			'\1'	/** An arbitrary value to indicate that this file is an invalid symlink. */

// use the macro `X()`, on the expectation that it'll be defined later
#define FILE_COLOUR_TABLE							\
	/* File Type								 */ \
	X(FC_REGULAR	, HL_REG		) /* \e[037m */ \
	X(FC_DIRECT		, HL_DIR		) /* \e[036m */ \
	X(FC_SYMLINK	, HL_LINK		) /* \e[035m */ \
	X(FC_EXEC		, HL_EXEC		) /* \e[031m */ \
	X(FC_PIPE		, HL_PIPE		) /* \e[033m */ \
	X(FC_SOCKET		, HL_SOCKET		) /* \e[032m */ \
	X(FC_MOUNT		, HL_MOUNT		) /* \e[034m */ \
	X(FC_CHR_DEV	, HL_CHRDEV		) /* \e[043m */ \
	X(FC_BLK_DEV	, HL_BLKDEV		) /* \e[046m */ \
	X(FC_WHITEOUT	, HL_WHITEOUT	) /* \e[107m */ \
	/* Permissions								 */ \
	X(FC_OW_DIR		, HL_OW_DIR		) /* \e[042m */ \
	X(FC_SUID_X		, HL_SUID_X		) /* \e[041m */ \
	X(FC_SUID_N		, HL_SUID_N		) /* \e[101m */ \
	X(FC_SGID_X		, HL_SGID_X		) /* \e[045m */ \
	X(FC_SGID_N		, HL_SGID_N		) /* \e[105m */ \
	X(FC_STIC_X		, HL_STIC_X		) /* \e[044m */ \
	X(FC_STIC_N		, HL_STIC_N		) /* \e[104m */ \
	/* Flags									 */ \
	X(FC_DATALESS	, HL_DATALESS	) /* \e[047m */ \
	/* Extension								 */ \
	X(FC_COMPRESSED	, HL_COMPRESSED	) /* ›B68558 */ \
	X(FC_IMAGE_FILE	, HL_IMAGE_FILE	) /* \e[095m */ \
	X(FC_VIDEO_FILE	, HL_VIDEO_FILE	) /* \e[091m */ \
	X(FC_AUDIO_UNCM	, HL_AUDIO_UNCM	) /* ›6ADAD8 */ \
	X(FC_AUDIO_COMP	, HL_AUDIO_COMP	) /* \e[092m */ \
	X(FC_TMP_BACKUP	, HL_TMP_BACKUP	) /* \e[090m */ \
/**/

/* —— Permission Colours ———————————————————————————————————————————————————— */

#define XATTR_COLOUR  toColour( .fg = 147	) // `'drwxr-xr-x@'` ›AFAFFF
#define ACL_COLOUR	  toColour( .fg = 39	) // `'.rw-r--r--+'` ›00B1FB

#define PERM_COLOUR_TABLE \
	X(PC_NONE		, PUNCT			) /* -- 0000 .--------- \e[090m */ \
	\
	X(PC_READ		, HL_READ		) /* -- 0444 .r--r--r-- \e[092m */ \
	X(PC_W_UG		, HL_W_UG		) /* -- 0220 .-w--w---- \e[093m */ \
	X(PC_W_OTH		, HL_W_OTH		) /* -- 0002 .------w-- \e[042m */ \
	X(PC_X_REG		, HL_X_REG		) /* 10 0111 .--x--x--x \e[031m */ \
	X(PC_X_NRG		, HL_X_NRG		) /* 04 0111 d--x--x--x \e[091m */ \
	\
	X(PC_SUID_X		, HL_SUID_X		) /* -- 4100 .--s------ \e[041m */ \
	X(PC_SUID_N		, HL_SUID_N		) /* -- 4000 .--S------ \e[101m */ \
	X(PC_SGID_X		, HL_SGID_X		) /* -- 2010 .-----s--- \e[045m */ \
	X(PC_SGID_N		, HL_SGID_N		) /* -- 2000 .-----S--- \e[105m */ \
	X(PC_STIC_X		, HL_STIC_X		) /* -- 1001 .--------t \e[044m */ \
	X(PC_STIC_N		, HL_STIC_N		) /* -- 1000 .--------T \e[104m */ \
	\
	X(PC_REA_EXE	, HL_REA_EXE	) /* -- 0555 .r-xr-xr-x ›E48256 */ \
	X(PC_WRT_EXE	, HL_WRT_EXE	) /* -- 0331 .-wx-wx--x ›DFAD81 */ \
	X(PC_REA_WRT	, HL_REA_WRT	) /* -- 0664 .rw-rw-r-- \e[094m */ \
	X(PC_RWX_ALL	, HL_RWX_ALL	) /* -- 0775 .rwxrwxr-x \e[034m */ \
/**/

/* —— Time —————————————————————————————————————————————————————————————————— */

#define DATETIME_SPACE		"  "
#define TIME_ERR_STR		"--" DATETIME_SPACE "-- --"	/**		   `'--··--·--'` ==				`'--··--·--'` */

#define DATE_FMT			"%a %e %b %y"				/**	 `"%a·%e·%b·%y"`	 ==	 `'Tue··8·Sep·26'`		  */
#define TIME_FMT			DATETIME_SPACE "%R"			/**				`"··%R"` ==				  `'  10:09'` */
#define DATETIME_FMT		DATE_FMT	 TIME_FMT		/**	 `"%a·%e·%b·%y··%R"` ==	 `'Tue··8·Sep·26··10:09'` */

#define TODAY_FMT			"Today"		 TIME_FMT		/**		  `"Today··%R"`	 ==			 `"Today··10:09"` */
#define YESTERDAY_FMT		"Yesterday"	 TIME_FMT		/**	  `"Yesterday··%R"`	 ==		 `"Yesterday··10:09"` */
#define DAY_BEFORE_FMT		"2 Days Ago" TIME_FMT		/**	 `"2 Days Ago··%R"`	 ==		`"2 Days Ago··10:09"` */

#define TIME_COLOUR_TABLE \
	X(TC_NOW	, toColour( .fg = 15, .style = G_BOLD  )) \
	X(TC_SEC	, toColour( .fg = RGB( 255, 255, 255 ) )) \
	X(TC_MIN	, toColour( .fg = RGB( 255, 255, 255 ) )) \
	\
	X(TC_THIS_HR, toColour( .fg = RGB( 235, 246, 255 ) )) \
	X(TC_LAST_HR, toColour( .fg = RGB( 219, 238, 255 ) )) \
	X(TC_TODAY	, toColour( .fg = RGB( 199, 227, 255 ) )) \
	\
	X(TC_YESTD	, toColour( .fg = RGB( 173, 211, 255 ) )) \
	X(TC_2DAYS	, toColour( .fg = RGB( 140, 185, 255 ) )) \
	X(TC_THIS_WK, toColour( .fg = RGB( 140, 185, 255 ) )) \
	\
	X(TC_LAST_WK, toColour( .fg = RGB( 117, 167, 255 ) )) \
	X(TC_THIS_MO, toColour( .fg = RGB(  97, 150, 255 ) )) \
	X(TC_LAST_MO, toColour( .fg = RGB(  77, 130, 255 ) )) \
	\
	X(TC_THIS_YR, toColour( .fg = RGB(  56, 109, 255 ) )) \
	X(TC_LAST_YR, toColour( .fg = RGB(   0,  58, 250 ) )) \
	\
	X(TC_OLDER	, toColour( .fg = RGB(   0,  27, 133 ) )) \
	X(TC_EPOCH	, toColour( .fg = RGB(   0,  27, 133 ) )) \
	\
	X(TC_ERROR	, toColour( .fg = 9		/* \e[091m */  )) \
	X(TC_FUTURE	, toColour( .fg = 1		/* \e[031m */  )) \
/**/

/* —— File Sizes ———————————————————————————————————————————————————————————— */

#define NO_SIZE_STR		"-"
#define MAJ_MIN_SEP		","

#define UNIT_MAJ_MIN	((unit_t)',')
#define UNIT_ZERO		((unit_t)'-')
#define UNIT_ERROR		((unit_t)'x')

#define UNIT_BYTE		((unit_t)'b')
#define UNIT_KILO		((unit_t)'k')
#define UNIT_MEGA		((unit_t)'M')
#define UNIT_GIGA		((unit_t)'G')
#define UNIT_TERA		((unit_t)'T')
#define UNIT_PETA		((unit_t)'P')
#define UNIT_EXA		((unit_t)'E')
#define UNIT_ZETA		((unit_t)'Z')
#define UNIT_YOTTA		((unit_t)'Y')
#define UNIT_RONNA		((unit_t)'R')
#define UNIT_QUETTA		((unit_t)'Q')

#define DO_PRINT_SIZE_UNIT(u) ( \
	(u) != UNIT_MAJ_MIN	&&	\
	(u) != UNIT_ERROR	&&	\
	(u) != UNIT_ZERO	&&	\
	(u) != UNIT_BYTE	&&	\
	(u) != '\0'				\
)

#define MAJ_COL_ANSI	ANSI_IFCOL( "37"		 ) // \e[37m
#define MIN_COL_ANSI	ANSI_IFCOL( "36"		 ) // \e[36m
#define MIN_COLOUR		  toColour( .fg = G_CYAN ) // \e[36m

#define SIZE_COLOUR_TABLE \
	/* value											  */ \
	X(SC_BB, toColour( .fg = G_BRT_GREEN	)) /* \e[092m */ \
	X(SC_BK, toColour( .fg = G_BRT_YELLOW	)) /* \e[093m */ \
	X(SC_BM, toColour( .fg = 216			)) /* ›FFAB81 */ \
	X(SC_BG, toColour( .fg = G_BRT_RED		)) /* \e[091m */ \
	X(SC_BT, toColour( .fg = 168			)) /* ›E85587 */ \
	/* units											  */ \
	X(SC_UB, toColour( .fg = G_GREEN		)) /* \e[032m */ \
	X(SC_UK, toColour( .fg = G_YELLOW		)) /* \e[033m */ \
	X(SC_UM, toColour( .fg = 208			)) /* ›FF8400 */ \
	X(SC_UG, toColour( .fg = G_RED			)) /* \e[031m */ \
	X(SC_UT, toColour( .fg = 125			)) /* ›BD0060 */ \
/**/

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

/* —— —— Type Definitions —— ——————————————————————————————————————————————————————————————————————————————————————— */

#define X(name, esc) name, // only unpack the names
typedef enum FileColour { FILE_COLOUR_TABLE FC_COUNT } FileColour;
typedef enum PermColour { PERM_COLOUR_TABLE PC_COUNT } PermColour;
typedef enum SizeColour { SIZE_COLOUR_TABLE SC_COUNT } SizeColour;
typedef enum TimeColour { TIME_COLOUR_TABLE TC_COUNT } TimeColour;
#undef X

/* —— —— Colour Enum Declarations —— ——————————————————————————————————————————————————————————————————————————————— */

const Colour file_colour_esc[FC_COUNT];
const Colour perm_colour_esc[PC_COUNT];
const Colour size_colour_esc[SC_COUNT];
const Colour time_colour_esc[TC_COUNT];

/* —— —— Function Declarations —— ——————————————————————————————————————————— */

#include "model/types.h"

bool doDimFile(const FileStat *const pFS);

FileColour setFileColour(const char *const name, const mode_t mode,
	const MountInfo *const mount, const struct stat *const pstat
);

#ifdef DEBUG_MODE
#	define clearScreen()
#else
#	define clearScreen() do { if (DO_CLEAR()) fputs(CLEAR_SCREEN, DO_COLOUR() ? stdout : stderr); } while (0)
#endif

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// spell:ignore strncol nodim
// spell:ignoreRegexp /(?<=\bG_)\w+\b|\b[bcdlps]?[rw-xSsTt]+\b|(?<![a-zA-Z])IFECOL(?:OUR)?\b/g
// spell:ignoreRegexp /(?<=›|HEX_)(?:[0-9A-F]{3,4}|[0-9A-F]{6}|[0-9A-F]{8})\b/g

#endif /* !GRAPHICS_INITIALIASED */
