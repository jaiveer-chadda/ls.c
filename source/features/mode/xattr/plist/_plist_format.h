/// @file features/mode/xattr/plist/_plist_format.h

#ifndef PLIST_FORMAT_H_
#define PLIST_FORMAT_H_

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define SPACES	" \t"
#define IFS		" \t\n"

/* ——————————————————————————————————————————————————————————————— */

#define ANSI8(numstr, ...) \
	CSI __VA_OPT__(__VA_ARGS__ ";") "38;5;" numstr END

/* ——————————————————————————————————————————————————————————————— */

#define DEFAULT_TAG_COL	((int16_t)225U)	// ›FFD5FF
#define EQUALS_SIGN_COL	((int16_t) 14U)	// \e[096m
#define ESCAPE_SEQ_COL	((int16_t) 12U)	// \e[094m

#define DFLT	DEFAULT_TAG_COL

#ifdef DEBUG_MODE
#	define NONE 52	/* ›690000 */
#else
#	define NONE -1
#endif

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
	X( true		,	 2 , NONE ) /* \e[032m */ \
	X( false	,	 1 , NONE ) /* \e[031m */ \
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

static const uint8_t RAINBOW[] = {
	/* ›8E5D5E */  95, // │ \e[031m 31 │ ›690000 52 │ ›BB5A5D 131 │ ›8E5D5E  95 │
	/* ›87875A */ 101, // │ \e[033m 33 │ ›5F5F00 58 │ ›AFAF52 143 │ ›87875A 101 │
	/* ›53885B */  65, // │ \e[032m 32 │ ›005F00 22 │ ›3BB154  71 │ ›53885B  65 │
	/* ›538888 */  66, // │ \e[036m 36 │ ›00605F 23 │ ›3BB1B0  73 │ ›538888  66 │
	/* ›5F5F8A */  60, // │ \e[034m 34 │ ›000263 17 │ ›5F5FB5  61 │ ›5F5F8A  60 │
	/* ›8E5D8A */  96, // │ \e[035m 35 │ ›690062 53 │ ›BB5AB3 133 │ ›8E5D8A  96 │
};

static const size_t RAINBOW_LEN = (sizeof(RAINBOW) / sizeof(RAINBOW[0]));

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !PLIST_FORMAT_H_ */

// spell:ignoreRegexp /(?<=›)[A-Z\d]{6}\b/g
