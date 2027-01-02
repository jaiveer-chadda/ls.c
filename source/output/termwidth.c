/// @file output/termwidth.c

#include <unistd.h> // isatty(), STDOUT_FILENO
#include <sys/ioctl.h> // ioctl(), struct winsize, TIOCGWINSZ

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#define UNINITIALISED ((unsigned short)-1)

/* ——————————————————————————————————————————————————————————————— */

unsigned short gettermwidth(void) {

	static unsigned short term_width = UNINITIALISED;
	if (term_width != UNINITIALISED) return term_width;

	/* ——————————————————————————————————————————————————————————————— */

	if (!isatty(STDOUT_FILENO)) return ( term_width = 0U );

    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1) return ( term_width = 0U );

    return ( term_width = ws.ws_col );
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
