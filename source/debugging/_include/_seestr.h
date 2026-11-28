/// @file debugging/_include/_seestr.h

#ifndef DEBUGGING__SEESTR_H_
#define DEBUGGING__SEESTR_H_

#ifdef DEBUG_MODE
#	define str_i ((int)*((char*)seestr__string__ + i))
#	define seestr__internal__(str__, len__, end__)																\
	do {																										\
		fflush(stdout);																							\
		fflush(stderr);																							\
		\
		const void *const seestr__string__ = str__;																\
		\
		for (int i = 0; i < len__; i++) {																		\
			switch (str_i) {																					\
				case '\\' : fputs("\33[36m\\\33[m" , stderr); break;											\
				case '\0' : fputs("\33[07m0""\33[m", stderr); break;											\
				case '\a' : fputs("\33[32m\\a\33[m", stderr); break;											\
				case '\b' : fputs("\33[31m\\b\33[m", stderr); break;											\
				case '\v' : fputs("\33[31m\\v\33[m", stderr); break;											\
				case '\f' : fputs("\33[31m\\f\33[m", stderr); break;											\
				case '\n' : fputs("\33[33m↩\n\33[m", stderr); break;											\
				case '\r' : fputs("\33[33m\\r\33[m", stderr); break;											\
				case '\t' : fputs("\33[34m-->\33[m", stderr); break;											\
				case ' '  : fputs("\33[34m""·\33[m", stderr); break;											\
				case '\33': fputs("\33[94m\\e\33[m", stderr); break;											\
				case '\x7F':fputs("\33[91m^?\33[m" , stderr); break;											\
				\
				default: {																						\
					if (0x01 <= str_i && str_i <= 0x09)	{ fprintf(stderr, "\33[91m\\%hu\33[m", str_i); break; }	\
					if (0x0A <= str_i && str_i <= 0x1F)	{ fprintf(stderr, "\33[92m\\x%X\33[m", str_i); break; }	\
					if (str_i & 128 /*(top bit set)*/ )	{ fprintf(stderr, "\33[95m\\x%X\33[m", str_i); break; }	\
					fputc(str_i, stderr);																		\
				}																								\
			}																									\
		}																										\
		\
		if (end__ != '\0') fputc(end__, stderr);																\
		fflush(stderr);																							\
	} while (0)

#	define seestr__arg3(str, len, end) seestr__internal__(((char*)(str)), ((int)(len)), ((char)(end)))
#	define seestr__arg2(str, len	 ) seestr__internal__(((char*)(str)), ((int)(len)), ((char)'\n' ))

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
