/// @file options/options.c

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include "strings.h"
#include "options.h"
#include "debugging.h"
#include "model/global.h"

static inline void allOptsOn(void), allFieldsOn(void);

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Initialise Options ——————————————————————————————————————————————————————————————————————————————————————————— */

/// @note `U_DO_COLOUR` doesn't need a default - it's the only option that'll will _always_ be set by `setOptions`.
static bool			U_DO_COLOUR;

static uint8_t		U_DEPTH			= 1;
static TimeType		U_SB_TIME		= M_TIME; /** The time to sort by, if `U_SORT_BY == SB_TIME`. */
static SortByField	U_SORT_BY		= SB_DEFAULT;
static uint8_t		U_MAX_LINKS		= MAXSYMLINKS;
static FlagType		U_FLAG_TYPE		= FT_SHRT;
static const char  *U_ICONFIG_PATH	= NULL;
static uint8_t		U_PLIST_TABSIZE	= 4;

#define X(name, default, isfield, setall, s_flag, ...)	\
	[(BO_ ## name)] = (binopt_t){		\
		.value		= (	default	),		\
		.is_field	= (	isfield	),		\
		.set_all	= (	setall	),		\
		.short_flag	= (	s_flag	),		\
		.long_flags	= {	__VA_ARGS__	}	\
	},

	binopt_t BINARY_OPTS[] = { BINARY_OPTIONS_TABLE };
#undef X

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— Generic Macros ——————————————————————————————————————————————————————————————————————————————————————————————— */

#ifndef t
#	define t 1 /* this doesn't do anything - it's just here to stop a rly annoying bug with my error checker */
#	define f 0
#endif

#define HAS_ARG		(optarg != NULL && optarg[0] != '\0')

#define ARG_EXISTS ((bool)( \
	(	  args_parsed + 1 < argc	) && \
	(argv[args_parsed + 1][0] != '-') && \
	(argv[args_parsed + 1][0] != '+')	 \
))

#define CONSUME_ARG		args_parsed++
#define UN_CONSUME_ARG	args_parsed--

/* —— Option/Optarg Macros ——————————————————————————————————————————— */

#define OPTARG_IS(str)	(optarg != NULL && strcmp(optarg, (str)) == 0)
#define OPTION_IS_(str)	(strcmp(opt + STRLEN("--"), (str)) == 0) // assume the `--` is already there when checking

#define OPT_1(a)			OPTION_IS_(a)
#define OPT_2(a, b)			OPTION_IS_(a) || OPTION_IS_(b)
#define OPT_3(a, b, c)		OPTION_IS_(a) || OPTION_IS_(b) || OPTION_IS_(c)
#define OPT_4(a, b, c, d)	OPTION_IS_(a) || OPTION_IS_(b) || OPTION_IS_(c) || OPTION_IS_(d)

#define GET_MACRO(_1, _2, _3, _4, NAME, ...) NAME
/** @note strings passed to this macro *should* *not* include the leading `--`. */
#define OPTION_IS(...) GET_MACRO(__VA_ARGS__, OPT_4, OPT_3, OPT_2, OPT_1)(__VA_ARGS__)

/* —— Binary Option Macros ——————————————————————————————————————————— */

#define ARR_LEN(array) ((int)(sizeof((array)) / sizeof((array)[0])))
#define NOT_REACHED_END_OF_ARR(idx, array) (((idx) < ARR_LEN((array))) && ((array)[(idx)] != NULL))

#define VALUE_OF(option) (BINARY_OPTS[(BO_ ## option)].value)

/* —————————————————————————————— */

#define SET_TIME_OPT(ttype) times[(ttype)] = true; U_SB_TIME = (ttype);

#define CHECK_TIME_SETS() do {							\
	switch (opt_i) {									\
		case BO_do_atime: SET_TIME_OPT(A_TIME); break;	\
		case BO_do_mtime: SET_TIME_OPT(M_TIME); break;	\
		case BO_do_ctime: SET_TIME_OPT(C_TIME); break;	\
		case BO_do_btime: SET_TIME_OPT(B_TIME); break;	\
		default: break;									\
	}													\
} while (0)

#define CHECK_LONG_FLAG(prefix, bool_val) do {							\
	snprintf(flag_buf, sizeof(CLIFlag_t), (prefix "%s"), base_flag);	\
	if (OPTION_IS(flag_buf)) {											\
		if ((equal_arg != NULL) && HAS_ARG) ERR_NO_ARGS();				\
		bin_opt->value = (bool_val);									\
		if (bool_val) CHECK_TIME_SETS();								\
		goto label_continue;											\
	}																	\
} while (0)

/* —— Error Macros ——————————————————————————————————————————————————— */

#define THROW_ERR(fmt, ...)										\
	do {														\
		fprintf(stderr, ("%s: " fmt "\n"), argv0, __VA_ARGS__);	\
		usage(EXIT_FAILURE);									\
		__builtin_unreachable(); \
	} while (0)

#define ERR_INVALID_OPT()	THROW_ERR("unknown option: `%s`", opt)
#define ERR_TAKES_ARG()		THROW_ERR("`%s` takes an argument", opt)
#define ERR_EMPTY_ARG()		THROW_ERR("argument for `%s` is empty", opt)
#define ERR_NO_ARGS()		THROW_ERR("`%s` doesn't take an argument", opt)
#define ERR_NO_OFF()		THROW_ERR("`+%c`: '+' can only be used for binary options", *chr)

#define ERR_BAD_ARG(args)	THROW_ERR("invalid argument `%s` for `%s`. possible arguments are: %s", optarg, opt, args)
#define ERR_DEPTH(max, min)	THROW_ERR(					\
	"invalid argument `%s` for `%s`. "					\
	"argument must be an integer between %zd and %zd.",	\
	optarg, opt, ((ssize_t)(max)), ((ssize_t)(min))		\
)

#define ERR_TIME_ARG() ERR_BAD_ARG(								\
	"\n - name (default)"	  "\n - (a|m|c|b)?time" "\n - size"	\
	"\n - uid"	 "\n - gid"	  "\n - inode"	"\n - devno"		\
	"\n - links" "\n - flags" "\n - mode"	"\n - none"			\
)

/* —— parse_numeric_arg() —————————————————————————————————————————————————————————————————————————————————————————— */

static inline any_t parse_numeric_arg(
	const char *const opt, const char *const optarg,
	const ssize_t min_val, const ssize_t max_val
) {
	if (!HAS_ARG) ERR_TAKES_ARG();

	char *p_end; // pointer to the end of the argument string
	const long int_arg = strtol(optarg, &p_end, BASE_10); // convert the string to a long

	if (!(min_val <= int_arg && int_arg <= max_val)	// if the resulting value is outside the set limits
		||	p_end <= optarg							// or no characters were read
		|| *p_end != '\0'							// or some characters _weren't_ read
	) ERR_DEPTH(min_val, max_val); // then we've failed - print an error message and exit with failure

	// otherwise, return the value as a generic integer
	return (any_t)int_arg;
}

/* ── ── setOptions() ── ─────────────────────────────────────────────────────────────────────────────────────────── */

int setOptions(const int argc, char *const *const argv) {
	// this is a shorthand which sets `DO_CLEAR` to true if the program's name begins with a `c`
	if (argv0[0] == 'c') VALUE_OF(DO_CLEAR) = true;

	/// `true`	if the colour should be determined automatically by the program.
	/// `false`	if the user specifies either `--colour=always` or `--colour=never`.
	bool colour_auto = true;
	bool times[TT_COUNT] = {0};

	int args_parsed;
	for (args_parsed = 1; args_parsed < argc; args_parsed++) {

		assert(argv != NULL && argv[args_parsed] != NULL,
			"neither argv itself, nor any of the elements of `argv[]` should be `NULL`"
		);

		/// The option to be parsed, including the leading `--`.
		const char *opt = argv[args_parsed];
		/// The argument given to an option either as `--opt arg`, or `--opt=arg`. An empty string if no arg is passed.
		const char *optarg = ARG_EXISTS ? argv[args_parsed + 1] : (char *){0};

		/* —— End Option Parsing ————————————————————————————————————————— */

		if (opt[0] != '-' && opt[0] != '+')		  break;
		if (OPTION_IS("--", "+-")) { CONSUME_ARG; break; }

		/* —— Single-Character Options ——————————————————————————————————— */

		if (opt[1] != '-') { // i.e. if `opt` looks like `-abc` or `+abc`
			// turn the option on, if the first char of `opt` was '-', and off if the first char was '+'
			const bool turn_opt = opt[0] == '-';

			// don't accept options which are just `-` or `+`
			if (opt[1] == '\0') ERR_INVALID_OPT();

			/* ————————————————————————————————— */

			// iterate through each of the character options, i.e. if `-abc` is passed, iterate through 'a', 'b', 'c'
			for (const char *chr = &opt[1]; *chr != '\0'; chr++) {

				// handle `-h` (print usage), and `+h` (throw error)
				if (*chr == 'h') {
					if (opt[0] == '-') usage(EXIT_SUCCESS);
					THROW_ERR("unknown option: `%ch`", opt[0]);
				}

				/* ————————————————————————————————— */

				// if the character option is an option that takes arguments
				if (*chr == SORT_BY_CHR_FLAG || *chr == DEPTH_CHR_FLAG) {
					// firstly make sure that we're not trying to turn flags with arguments off
					//	because, e.g. `+L3` (opposite of `--level=3`) doesn't make any sense
					if (turn_opt == false) ERR_NO_OFF();

					// set `opt` to a representation of the command line arg passed
					//	this isn't strictly necessary, but it makes error messages far clearer
					opt = (char[3]){ opt[0], *chr }; // e.g. opt[0] = '-', *chr = 'a' => `{ '-', 'a', '\0' }` == `"-a"`

					// find where the argument starts, making sure to ignore the equals sign if necessary
					optarg = chr + (chr[1] == '=' ? 2 : 1);

					// since we don't consume a command line arg, we have to adjust the argument count
					//	(see the `--option=arg` section for a full explanation)
					UN_CONSUME_ARG;

					// we've now set up `opt` and `optarg` as if the option was passed as a normal long flag
					//	so we can now just send each of the cases off to be parsed by the usual sections
					switch (*chr) {
						case SORT_BY_CHR_FLAG: goto parse_sort_by;
						case   DEPTH_CHR_FLAG: goto parse_depth;
						default: __builtin_unreachable(); // impossible case
					}
				}

				/* ————————————————————————————————— */

				// iterate through all possible binary flags, and turn each one on/off if they're found
				for (binoptidx_t opt_i = 0; opt_i < BINOPT_COUNT; opt_i++) {
					binopt_t *const bin_opt = &BINARY_OPTS[opt_i];

					// if the char matches the defined short flag...
					if (*chr == bin_opt->short_flag) {
						// turn the option on/off
						bin_opt->value = turn_opt;
						// and then move on to parsing the next char, bypassing the error message
						goto next_char;
					}
				}

				/* ————————————————————————————————— */

				// only print this error if none of the character options match
				//	either the argument options or binary options
				THROW_ERR("unknown option: `%c%c`", opt[0], *chr);

			next_char:
				continue;
			}

			// if a string of single-char options was passed and parsed, then move on to the next arg in `argv`
			continue;
		}

		/* ——————————————————————————————————————————————————————————————— */

		assert(opt[0] == '-' && opt[1] == '-' && opt[2] != '\0',
			"all options that don't start with `--` should have been filtered out by now"
		);

		/* —— Check for `--option=arg` ——————————————————————————————————— */

		// find the the first equals sign in the string
		char *const equal_arg = strchr(opt, '=');

		// if there wasn't an equals sign, then just continue as usual
		if (equal_arg != NULL) {
			// set the charater after the equals sign to be the new start of the argument
			optarg = equal_arg + 1;

			// since all options-checking statements below track whether they've been passed an argument (in order to
			//	accurately track where the filenames begin), we need to let them know that even though they see an
			//	argument, we shouldn't increment the flag counter - hence we decrement it here with `UN_CONSUME_ARG`
			UN_CONSUME_ARG;

			// catch inputs like `--option=`, which don't have any argument after the equals
			if (optarg[0] == '\0') ERR_EMPTY_ARG();

			// convert the equals sign into a nullbyte, so `opt` is now separated from `optarg`, while still using the
			//	same memory, and so both variables can work as standard c-strings
			*equal_arg = '\0';
		}

		/* —— --help ————————————————————————————————————————————————————— */

		if (OPTION_IS("help")) usage(EXIT_SUCCESS);

		/* —— --sort-by —————————————————————————————————————————————————— */

		if (OPTION_IS("no-sort")) { U_SORT_BY = SB_NONE; continue; }

		if (OPTION_IS("sort", "sort-by", "rsort")) {
			// if the sort should be reversed, flip the boolean representing the sorting order
			if (OPTION_IS("rsort")) {
				VALUE_OF(DO_REVERSE_SORT) = !VALUE_OF(DO_REVERSE_SORT);
			}

		parse_sort_by:

			if		(OPTARG_IS("none" )						 ) U_SORT_BY = SB_NONE	;
			else if	(OPTARG_IS("name" )						 ) U_SORT_BY = SB_NAME	;
			else if	(OPTARG_IS("size" )						 ) U_SORT_BY = SB_SIZE	;
			else if	(OPTARG_IS("inode")	|| OPTARG_IS("inum" )) U_SORT_BY = SB_INODE	;
			else if	(OPTARG_IS("devno")						 ) U_SORT_BY = SB_DEVNO	;
			else if	(OPTARG_IS("uid"  )	|| OPTARG_IS("user" )) U_SORT_BY = SB_UID	;
			else if	(OPTARG_IS("gid"  )	|| OPTARG_IS("group")) U_SORT_BY = SB_GID	;
			else if	(OPTARG_IS("links")	|| OPTARG_IS("nlink")) U_SORT_BY = SB_NLINK	;
			else if	(OPTARG_IS("flags")						 ) U_SORT_BY = SB_FLAGS	;
			else if	(OPTARG_IS("type" )						 ) U_SORT_BY = SB_TYPE	;
			else if	(OPTARG_IS("mode" ) || OPTARG_IS("perms")) U_SORT_BY = SB_MODE	;
			else if	(OPTARG_IS("time" )						 ) U_SORT_BY = SB_TIME	;

			//	 if  (	the arg is valid & its len >= 1	 ) && ( arg is [a single char] + "time" )
			else if ((optarg != NULL && optarg[0] != '\0') && (strcmp(optarg + 1, "time") == 0) ) {
				U_SORT_BY = SB_TIME;

				// now we know that `optarg =~ /.time/`, determine which sort to use based on its first letter
				switch (optarg[0]) {
					case 'a': U_SB_TIME = A_TIME; break;
					case 'm': U_SB_TIME = M_TIME; break;
					case 'c': U_SB_TIME = C_TIME; break;
					case 'b': U_SB_TIME = B_TIME; break;
					default	: ERR_TIME_ARG(); // else optarg is something like `xtime`
				}
			}

			else if	(HAS_ARG) ERR_TIME_ARG();
			else			  ERR_TAKES_ARG();

			CONSUME_ARG;
			continue;
		}

		/* —— --colour ——————————————————————————————————————————————————— */

		// just providing an easier way to turn colour off
		if (OPTION_IS("no-colour", "no-color")) {
			colour_auto = false, U_DO_COLOUR = false;
			continue;
		}

		if (OPTION_IS("colour", "color")) {
			// if the option is `--colour`, assume that the user passed `always` or `never` as an argument,
			//	and set `colour_auto` to false
			colour_auto = false;
			if (OPTARG_IS("always")) { U_DO_COLOUR = true ; CONSUME_ARG; continue; }
			if (OPTARG_IS("never" )) { U_DO_COLOUR = false; CONSUME_ARG; continue; }
			if (OPTARG_IS("auto"  )) { colour_auto = true ; CONSUME_ARG; continue; }
			// ↑ only if they passed `auto`, should we set `colour_auto` back to true
			if (HAS_ARG) ERR_BAD_ARG("always, never, auto");

			// if no argument is given, then, like `ls`, assume `--colour` means `--colour always`
			U_DO_COLOUR = true;
			continue;
		}

		/* —— --flags ———————————————————————————————————————————————————— */

		if (OPTION_IS("flags")) {
			if (OPTARG_IS("base" ) || OPTARG_IS("raw")) { U_FLAG_TYPE = FT_BASE; CONSUME_ARG; continue; }
			if (OPTARG_IS("long" )					  ) { U_FLAG_TYPE = FT_LONG; CONSUME_ARG; continue; }
			if (OPTARG_IS("short")					  ) { U_FLAG_TYPE = FT_SHRT; CONSUME_ARG; continue; }
			if (OPTARG_IS("tiny" )					  ) { U_FLAG_TYPE = FT_TINY; CONSUME_ARG; continue; }

			if (HAS_ARG) ERR_BAD_ARG("base/raw, long, short (default), tiny");

			// if there's no arg, then match the rest of the other field options, and turn the `flags` field on
			//	this is similar to `--colour`, except that it changes a binary field instead
			VALUE_OF(do_flags) = true; continue;
		}

		/* —— --depth ———————————————————————————————————————————————————— */

		if (OPTION_IS("depth", "level")) {
		parse_depth:
			U_DEPTH = (uint8_t)parse_numeric_arg(opt, optarg, 0, RECURSION_LIMIT);
			CONSUME_ARG; continue;
		}

		/* —— --max-links ———————————————————————————————————————————————— */

		if (OPTION_IS("max-links")) {
			U_MAX_LINKS = (uint8_t)parse_numeric_arg(opt, optarg, 1, MAXSYMLINKS);
			CONSUME_ARG; continue;
		}

		/* —— --tabsize —————————————————————————————————————————————————— */

		if (OPTION_IS("tabsize")) {
			U_PLIST_TABSIZE = (uint8_t)parse_numeric_arg(opt, optarg, 0, UINT8_MAX);
			CONSUME_ARG; continue;
		}

		/* —— --iconfig-path ————————————————————————————————————————————— */

		if (OPTION_IS("iconfig", "iconfig-path", "icon-config")) {
			if (!HAS_ARG) ERR_TAKES_ARG();
			U_ICONFIG_PATH = optarg;

			CONSUME_ARG;
			continue;
		}

		/* —— All Fields ————————————————————————————————————————————————— */

		if (OPTION_IS("all-fields"))	{ allFieldsOn();			  continue; }
		if (OPTION_IS("all"))			{ allFieldsOn(); allOptsOn(); continue; }

		/* —— Binary Options ————————————————————————————————————————————— */

		CLIFlag_t flag_buf;

		// iterate through the binary options and check them one at a time
		for (binoptidx_t opt_i = 0; opt_i < BINOPT_COUNT; opt_i++) {
			binopt_t *const bin_opt = &BINARY_OPTS[opt_i];

			// then iterate through all the possible long flags for each bin opt, and check those
			for (int flag_i = 0; NOT_REACHED_END_OF_ARR(flag_i, bin_opt->long_flags); flag_i++) {
				const char *const base_flag = bin_opt->long_flags[flag_i];
				if (base_flag[0] == '\0') continue;

				CHECK_LONG_FLAG(""   , true ); // check standard `--...` flag
				CHECK_LONG_FLAG("do-", true ); // check `--do-...` flag
				CHECK_LONG_FLAG("no-", false); // check `--no-...` flag
			}
		}

		/* —— Invalid Options ———————————————————————————————————————————— */

		// any input that hasn't been matched above should be treated as an invalid option
		ERR_INVALID_OPT();

		/* —— `label_continue` ——————————————————————————————————————————— */

	// this label is used to break out of nested loops, like the one above that parses binary opts
	label_continue:
		continue;
	}

	/* —— Post-Loop Logic & Return ——————————————————————————————————— */

	// if `--colour` wasn't set, or if `--colour=auto` was given, then determine whether colour should be used
	if (colour_auto) U_DO_COLOUR = doColourAuto();

	// if none of the times were set, then just return as usual (and let the default time string be displayed)
	if (!(times[A_TIME] || times[M_TIME] || times[C_TIME] || times[B_TIME])) {
		return args_parsed;
	}

	/* ————————————————————————————————— */

	// if any of the times _were_ set by the user, then firstly, reset them all
	VALUE_OF(do_atime) = false, VALUE_OF(do_mtime) = false, VALUE_OF(do_ctime) = false, VALUE_OF(do_btime) = false;

	// then, iterate through the possible times, and activate each of those that were set
	// this is done so that if a user just specifies, e.g. `--atime`, the program doesn't display the mtime _and_ atime
	for (TimeType type = 0; type < TT_COUNT; type++) {
		if (!times[type]) continue;

		switch (type) {
			case A_TIME: VALUE_OF(do_atime) = true; break;
			case M_TIME: VALUE_OF(do_mtime) = true; break;
			case C_TIME: VALUE_OF(do_ctime) = true; break;
			case B_TIME: VALUE_OF(do_btime) = true; break;
			default: break;
		}
	}

	// returns how many options were parsed, and therefore where the names of the files/directories start
	return args_parsed;
}

/* —— all Opts/Fields On() ——————————————————————————————————————————— */

static inline void allOptsOn(void) {
	for (binoptidx_t opt_i = 0; opt_i < BINOPT_COUNT; opt_i++) {
		BINARY_OPTS[opt_i].value = BINARY_OPTS[opt_i].set_all;
	}
	U_FLAG_TYPE = FT_BASE;
}

static inline void allFieldsOn(void) {
	for (binoptidx_t opt_i = 0; opt_i < BINOPT_COUNT; opt_i++) {
		if (BINARY_OPTS[opt_i].is_field) {
			BINARY_OPTS[opt_i].value = true;
		}
	}
}

/* —— Define Getter Functions —————————————————————————————————————————————————————————————————————————————————————— */

const char *ICONFIG_PATH(void) { return U_ICONFIG_PATH	; }
SortByField SORT_BY		(void) { return U_SORT_BY		; }
TimeType SORT_TIME		(void) { return U_SB_TIME		; }
FlagType FLAG_TYPE		(void) { return U_FLAG_TYPE		; }
uint8_t	PLIST_TABSIZE	(void) { return U_PLIST_TABSIZE	; }
uint8_t MAX_LINKS		(void) { return U_MAX_LINKS		; }
uint8_t O__DEPTH		(void) { return U_DEPTH			; }
bool DO_COLOUR			(void) { return U_DO_COLOUR		; }

// create very basic getter functions for each of the binary options
#define X(name, ...) inline bool name(void) { return VALUE_OF(name); }
	BINARY_OPTIONS_TABLE
#undef X

/* ————————————————————————————————————————————————————————— */

inline bool do_time_t(TimeType type) {
	static bool (*const funcs[])(void) = {
		[A_TIME] = do_atime,
		[M_TIME] = do_mtime,
		[C_TIME] = do_ctime,
		[B_TIME] = do_btime,
	};

	return funcs[type]();
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
