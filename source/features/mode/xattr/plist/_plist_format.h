/// @file features/mode/xattr/plist/_plist_format.h

#ifndef PLIST_FORMAT_H_
#define PLIST_FORMAT_H_

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define SPACES	" \t"
#define IFS		" \t\n"
#define INDENT_SIZE 4

#define DATA_PRINT_LINE_LEN 120

/* ——————————————————————————————————————————————————————————————— */

#define ANSI8(numstr, ...) \
	CSI __VA_OPT__(__VA_ARGS__ ";") "38;5;" numstr END

/* ——————————————————————————————————————————————————————————————— */

#define DEFAULT_TAG_COL	((int16_t)225U)	// ›FFD5FF
#define EQUALS_SIGN_COL	((int16_t) 14U)	// \e[096m
#define ESCAPE_SEQ_COL	((int16_t) 12U)	// \e[094m

#define DFLT	DEFAULT_TAG_COL
#define NONE	-1

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define UNKNOWN_TYPE_INFO \
	X( UNKNOWN	,  125 ,  125 ) /* ›BD0060 */
#define PLIST_TYPE_TABLE \
	X( plist	,	13 , NONE ) /* \e[095m */ \
	X( array	,	11 , NONE ) /* \e[093m */ \
	X( dict		,	 9 , NONE ) /* \e[091m */ \
	X( key		,	 4 ,   12 ) /* \e[094m */ \
	\
	X( data		,	 5 , NONE ) /* \e[035m */ \
	X( date		, DFLT ,	4 ) /* \e[034m */ \
	X( real		, DFLT ,  216 ) /* ›FFAB81 */ \
	X( true		, NONE ,	2 ) /* \e[032m */ \
	X( false	, NONE ,	1 ) /* \e[031m */ \
	X( string	, DFLT ,   10 ) /* \e[092m */ \
	X( integer	, DFLT ,  216 ) /* ›FFAB81 */ \
/**/

/* ——————————————————————————————————————————————————————————————— */

#define X(type, ...) PLT_##type,
typedef enum PLTagType { PLIST_TYPE_TABLE PLT_COUNT, PLT_UNKNOWN = PLT_COUNT } PLTagType;
#undef X

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

typedef struct PLTagInfo {
	const char *const string;
	const size_t length;
	const int16_t tag_col, con_col;
} PLTagInfo;

#define X(type, ...) [PLT_##type] = { (#type), STRLEN(#type), __VA_ARGS__ },
static const PLTagInfo PLIST_TAG_INFO[PLT_COUNT + 1] = { PLIST_TYPE_TABLE UNKNOWN_TYPE_INFO };
#undef X

#undef DFLT

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !PLIST_FORMAT_H_ */

// spell:ignoreRegexp /(?<=›)[A-Z\d]{6}\b/g
