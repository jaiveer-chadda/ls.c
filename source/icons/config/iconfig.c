/// @file icons/config/iconfig.c

#include "malloc.h"
#include "iconfig.h"
#include "debugging.h"

/* ——————————————————————————————————————————————————————————————— */

Icon *ICON_DEFINITIONS = NULL;
size_t ICON_DEFS_COUNT = 0;

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void initIconConfig(void) {
	// return;

	static bool did_init = false;

	if (did_init) return;
	did_init = true;

	/* ——————————————————————————————————————————————————————————————— */

	const char *const config_path = getIconConfigPath();
	if (!config_path) return;

	/* ——————————————————————————————————————————————————————————————— */

	const bool read_success = readIconConfigFile(config_path);
	if (!read_success) return;

	/* ——————————————————————————————————————————————————————————————— */

	// exit(0);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void deinitIconConfig(void) {
	for (size_t i = 0; i < ICON_DEFS_COUNT; i++) efree(ICON_DEFINITIONS[i].pattern);
	efree(ICON_DEFINITIONS);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
