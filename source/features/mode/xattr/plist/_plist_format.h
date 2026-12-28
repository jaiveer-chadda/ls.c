/// @file features/mode/xattr/plist/_plist_format.h

#ifndef PLIST_FORMAT_H_
#define PLIST_FORMAT_H_

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define SPACES	" \t"
#define IFS		" \t\n"
#define INDENT_SIZE 4

#define DATA_PRINT_LINE_LEN 120

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define PLIST_TYPE_TABLE \
	X( plist	) \
	X( array	) \
	X( dict		) \
	X( key		) \
	\
	X( data		) \
	X( date		) \
	X( real		) \
	X( true		) \
	X( false	) \
	X( string	) \
	X( integer	) \
/**/

#define PL_TAG_MAXLEN STRLEN("integer")

/* ——————————————————————————————————————————————————————————————— */

#define X(type) PLT_##type,
typedef enum PListTagType {
	PLIST_TYPE_TABLE
	PLT_COUNT,
	PLT_UNKNOWN = PLT_COUNT
} PListTagType;
#undef X

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define X(type) [PLT_##type] = #type,
static const char PLIST_TAG_STRS[PLT_COUNT + 1][PL_TAG_MAXLEN + 1] = {
	PLIST_TYPE_TABLE
	[PLT_UNKNOWN] = "CNT/UNK"
};
#undef X

#define X(type) [PLT_##type] = STRLEN(#type),
static const size_t PLIST_TAG_LENS[PLT_COUNT] = { PLIST_TYPE_TABLE };
#undef X

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

typedef int16_t ansi8b_t;
typedef struct PLColourPair { ansi8b_t tag, content; } PLColourPair;

#define DEFAULT_TAG_COL ((ansi8b_t)225U)	// ›FFD5FF

#define DFLT	DEFAULT_TAG_COL
#define NONE	-1

static const PLColourPair PLIST_TAG_COLS[PLT_COUNT + 1] = {
	[PLT_UNKNOWN] =	{  125 ,  125 }	, // ›BD0060

	[PLT_plist	] =	{	13 , NONE }	, // \e[095m
	[PLT_array	] =	{	11 , NONE }	, // \e[093m
	[PLT_dict	] =	{	 9 , NONE }	, // \e[091m
	[PLT_key	] =	{	12 , NONE }	, // \e[094m

	[PLT_data	] =	{ DFLT ,	5 }	, // \e[035m
	[PLT_date	] =	{ DFLT ,	4 }	, // \e[034m
	[PLT_real	] =	{ DFLT ,  216 }	, // ›FFAB81
	[PLT_true	] =	{ NONE ,	2 }	, // \e[032m
	[PLT_false	] =	{ NONE ,	1 }	, // \e[031m
	[PLT_string	] =	{ DFLT ,   10 }	, // \e[092m
	[PLT_integer] =	{ DFLT ,  216 }	, // ›FFAB81
};
#undef DFLT

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !PLIST_FORMAT_H_ */

// spell:ignoreRegexp /(?<=›)[A-Z\d]{6}\b/g
