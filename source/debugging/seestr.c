/// @file debugging/seestr.c

#include <stdio.h>

void d__seestr(const char *const str, const size_t len, const char end) {
	fflush(stdout);
	fflush(stderr);

	for (size_t i = 0; i < len; i++) {
		switch (str[i]) {
			case '\\' : fputs("\33[36m\\\33[m" , stderr); break;
			case '\0' : fputs("\33[07m\\0\33[m", stderr); break;
			case '\a' : fputs("\33[32m\\a\33[m", stderr); break;
			case '\b' : fputs("\33[31m\\b\33[m", stderr); break;
			case '\v' : fputs("\33[31m\\v\33[m", stderr); break;
			case '\f' : fputs("\33[31m\\f\33[m", stderr); break;
			case '\n' : fputs("\33[33m↩\n\33[m", stderr); break;
			case '\r' : fputs("\33[33m\\r\33[m", stderr); break;
			case '\t' : fputs("\33[34m-->\33[m", stderr); break;
			case ' '  : fputs("\33[34m""·\33[m", stderr); break;
			case '\33': fputs("\33[94m\\e\33[m", stderr); break;
			case '\x7F':fputs("\33[91m^?\33[m" , stderr); break;

			default: {
				if (0x01 <= str[i] && str[i] <= 0x09) { fprintf(stderr, "\33[91m\\" "%hhu\33[m", str[i]); break; }
				if (0x0A <= str[i] && str[i] <= 0x1F) { fprintf(stderr, "\33[92m\\x%02hhX\33[m", str[i]); break; }
				if (str[i] & 128 /*(top bit set)*/	) { fprintf(stderr, "\33[95m\\x%02hhX\33[m", str[i]); break; }
				fputc(str[i], stderr);
			}
		}
	}

	if (end != '\0') fputc(end, stderr);
	fflush(stderr);
}
