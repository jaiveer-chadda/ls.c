/// @file icons/config/iconfig.h

#ifndef ICONFIG_H_
#define ICONFIG_H_

#include <stdbool.h>

#define DEFAULT_CONFIG_DIR	"looksee"
#define DEFAULT_ICON_FILE	"icons.conf"

const char *getIconConfigPath(void);
bool readIconConfigFile(const char *const config_path);

#endif /* !ICONFIG_H_ */
