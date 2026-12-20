/// @file features/mode/xattr.c

#include <sys/xattr.h>

#include "features/features.h"

// @
bool checkXattr(const path_t path) {
	return listxattr(path, NULL, 0, XATTR_NOFOLLOW | XATTR_NOFOLLOW_ANY) > 0;
}
