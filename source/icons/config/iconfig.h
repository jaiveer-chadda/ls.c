/// @file icons/config/iconfig.h

#ifndef ICONFIG_H_
#define ICONFIG_H_

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#include <stdbool.h>
#include "icons/icons.h"

#define DEFAULT_CONFIG_DIR	"looksee"
#define DEFAULT_ICON_FILE	"icons.conf"

/* ——————————————————————————————————————————————————————————————— */

const char *getIconConfigPath(void);
bool readIconConfigFile(const char *const config_path);

/* ——————————————————————————————————————————————————————————————— */

typedef enum IconType {
	ICTYPE_FILENAME, ICTYPE_DIRNAME,
	ICTYPE_FILE_EXT, ICTYPE_DIR_EXT,
	ICTYPE_COUNT
} IconType;

#if defined(DEBUG_MODE)
#define STRINGIFY_IC_TYPE(type) (						\
	(type) == ICTYPE_FILENAME	? "'   ' - file name" :	\
	(type) == ICTYPE_FILE_EXT	? "'.* ' - file ext " :	\
	(type) == ICTYPE_DIRNAME	? "'  /' - dir  name" :	\
	(type) == ICTYPE_DIR_EXT	? "'.*/' - dir  ext " :	\
	/**/						  "' ? ' - UNKNOWN  "	\
)
#endif

/* ——————————————————————————————————————————————————————————————— */

// initialised in `iconfig.c`
extern Icon	 *ICON_DEFINITIONS[ICTYPE_COUNT];
extern size_t ICON_DEFS_COUNTS[ICTYPE_COUNT];

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !ICONFIG_H_ */
