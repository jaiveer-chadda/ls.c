/// @file debugging/debugging.c

#include <time.h>
#include <stdio.h>
#include <wchar.h>
#include <stdarg.h>
#include <execinfo.h>

#define DEBUGGING_IMPLEMENTATION
#include "debugging.h"
#include "_defs.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

typedef struct LogLevel {
	char name[10];
	uint16_t colour;
} LogLevel;

#define X(name, ...) [LL_##name] = { #name, __VA_ARGS__ },
	static const LogLevel LOG_LEVELS[] = { LOG_LEVEL_TABLE };
#undef X

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void d__debug(
	const LogLevelIdx level_,
	const char *const time, const int lineno,
	const char *const file, const char *const func,
	const char *const fmt, ...
) {
	const LogLevel level = LOG_LEVELS[level_ < LL_COUNT ? level_ : LL_DEBUG];

	const bool leading_nl = fmt[0] == '\n';
	if (leading_nl) { flush(); fputc('\n', stderr); }

	/* ———————————————————————————————————————————————————————————————————— */

	const bool has_bg = HAS_BG(level.colour);
	const char *const fg = has_bg ? "\33[38;5;16m" : "";

	toStderr(BOLD ANSI("%hu")"%s"				,			level.colour, fg); // colour
	toStderr(D("[ ")BOLD"%-*s"	D("]")		 " ", NAME_LEN, level.name		); //	[ WARNING ]
	toStderr(D("[")		"%*s"	D("]")		 " ", TIME_LEN, time			); //		[02:41:15]
	toStderr(ANSI8(217)	"%*s"SP	D("@")		 " ", FUNC_LEN, func			); //			getTargetInfo @
	toStderr(ANSI("%hu")"%s"					,			level.colour, fg); // colour
	toStderr(			"%-*s"	ANSI8(111)	 " ", FILE_LEN, REL_PATH(file)	); //				info/get-file-info.c
	toStderr(D("(")		"%*d"	D(")")		 " ", LNNO_LEN, lineno			); //					(110)
	toStderr(ANSI("%hu")"%s" BOLD				,			level.colour, fg); // colour

	/* ———————————————————————————————————————————————————————————————————— */

	// fill the buffer with the output of `printf`
	char *pbuffer;
	va_list va_args;

	va_start(va_args, fmt); // `fmt` is the last known fixed argument
	vasprintf(&pbuffer, fmt + leading_nl, va_args);
	va_end(va_args);

	/* —————————————————————————————————— */

	if (has_bg) fputc(' ', stderr);
	for (const char *chr = pbuffer; *chr != '\0'; chr++) {
		fputc(*chr, stderr);
		if (*chr == '\n') toStderr("%*s", TOTAL_LEN, "");
	}
	if (has_bg) fputc(' ', stderr);

	/* —————————————————————————————————— */

	free(pbuffer);
	toStderr(RESET "\n");
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void d__line(const uint8_t len) {
	toStderr("%s", DIM);
	for (uint8_t i = 0; i < len; i++) fputwc(L'─', stderr);
	toStderr("%s\n", RESET);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void d__sleep(const double time) {
	if (time <= 0.0) return;

	const time_t secs = (time_t)time;
	const long  nsecs = (long)((time - (double)secs) * 1E9);

	const struct timespec rqtp = { secs, nsecs };

	errno = 0;

	const int retcode = nanosleep(&rqtp, NULL);
	const int err_no = errno;

	if (retcode != 0) {
		if (err_no == EINTR) exit(128 + SIGINT);
		debug(ERROR, "`nanosleep` failed with errno %d - %s", err_no, strerror(err_no));
	}
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void d__stacktrace(void) {
	void *stack_buffer[STACK_MAX];
	// get the current stack return addresses, putting them into the `stack_buffer` array
	int stack_count = backtrace(stack_buffer, STACK_MAX);
	// translate addresses into strings
	char **stack = backtrace_symbols(stack_buffer, stack_count);

	dline();

	if (stack == NULL) {
		debug(ERROR, "`stacktrace` failed");
		dline();
		return;
	}

	toStderr("──────── function call stack (depth: %d) ────────\n", stack_count);

	// starting at `i = 1` avoids the stacktrace listing `d__stacktrace` in the stack
	for (int i = 1; i < stack_count; i++) {
		toStderr("[%d] %s\n", i - 1, stack[i]);
	}
	free(stack);

	dline();
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// spell:ignore LNNO
