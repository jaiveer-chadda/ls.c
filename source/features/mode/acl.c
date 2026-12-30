/// @file features/mode/acl.c

#include <sys/acl.h>

#include "malloc.h"

#include "model/stat-model.h"
#include "features/features.h"

static const ACLsInfo ACL_DUMMY__ = {0};

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// +
ACLsInfo *checkACL(const path_t path) {
	acl_t const p_acl = acl_get_link_np(path, ACL_TYPE_EXTENDED);
	acl_free(p_acl);

	return (ACLsInfo*)(p_acl ? &ACL_DUMMY__ : NULL);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void freeACL(const ACLsInfo *const acl) {
	if (acl != &ACL_DUMMY__ && acl != NULL) efree(acl);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
