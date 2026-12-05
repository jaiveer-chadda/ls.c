/// @file icons/config/iconfig.h

#ifndef ICONFIG_H_
#define ICONFIG_H_

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#include <stdbool.h>
#include "icons/icons.h"

#define DEFAULT_CONFIG_DIR	"looksee"
#define DEFAULT_ICON_FILE	"icons.conf"

#define ICON_DEFS_INIT_SIZE	32

/* ——————————————————————————————————————————————————————————————— */

const char *getIconConfigPath(void);
bool readIconConfigFile(const char *const config_path);

/* ——————————————————————————————————————————————————————————————— */

// initialised in `iconfig.c`
extern Icon *ICON_DEFINITIONS;
extern size_t ICON_DEFS_COUNT;

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !ICONFIG_H_ */
