/// @file debugging/_include/_seestr.h

#ifndef DEBUGGING__SEESTR_H_
#define DEBUGGING__SEESTR_H_

#ifdef DEBUG_MODE
	void d__seestr(const char *const str, const size_t len, const char end);

#	define seestr__arg3(str, len, end) d__seestr(((char*)(str)), ((int)(len)), ((char)(end)))
#	define seestr__arg2(str, len	 ) d__seestr(((char*)(str)), ((int)(len)), ((char)'\n' ))

#	define seestr__dispatch(_1, _2, _3, NAME, ...) NAME
#	define seestr(str, len, ...) \
		seestr__dispatch(str, len __VA_OPT__(,) __VA_ARGS__, seestr__arg3, seestr__arg2) \
			(str, len __VA_OPT__(,) __VA_ARGS__)

#	define seechr(chr__) seestr(((char[]){ (chr__), '\0' }), 1, '\0');
#else
#	define seestr(str, len, ...)
#	define seechr(chr)
#endif /* DEBUG_MODE */

#endif /* !DEBUGGING__SEESTR_H_ */
