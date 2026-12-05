/// @file icons/config/iconfig.c

#include "iconfig.h"
#include "debugging.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void initIconConfig(void) {
	// exit(0);
	// return;

	static bool did_init = false;

	if (did_init) return;
	did_init = true;

	/* ——————————————————————————————————————————————————————————————— */

	const char *const config_path = getIconConfigPath();
	if (!config_path) return;

	const bool read_success = readIconConfigFile(config_path);
	if (!read_success) return;

	/* ——————————————————————————————————————————————————————————————— */

	// fflush(stdout); fflush(stderr); dline();
	// exit(0);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
