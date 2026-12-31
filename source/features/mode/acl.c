/// @file features/mode/acl.c

#include <sys/acl.h>

#include "malloc.h"
#include "debugging.h"

#include "options/options.h"
#include "model/stat-model.h"
#include "features/features.h"

static const ACLList ACL_DUMMY__ = {0};

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

// +
ACLList *checkACL(const path_t path) {
	acl_t const p_acl = acl_get_link_np(path, ACL_TYPE_EXTENDED);
	acl_free(p_acl);

	{ /*TEMP*/
		static bool did_warn = false;
		if (!did_warn && LIST_ACLS()) debug(WARNING, "`--acl` / `-+` not implemented");
		did_warn = true;
	}

	return (ACLList*)(p_acl ? &ACL_DUMMY__ : NULL);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

void freeACL(const ACLList *const acl) {
	if (acl != &ACL_DUMMY__ && acl != NULL) efree(acl);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
