/// @file output/print-file.c

#include <stdio.h>
#include <string.h>

#include "output.h"
#include "malloc.h"
#include "debugging.h"
#include "icons/icons.h"
#include "options/options.h"
#include "features/features.h"

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline void printFields(const FileStat *const pFS);
static inline void print_suff(const FileStat *const pFS, size_t *const line_len);
static inline bool stopRecursing(const FileStat *const pFS, const uint8_t depth, const lines_t new_lines);

/* —— printFile() —————————————————————————————————————————————————————————————————————————————————————————————————— */

void printFile(const FileStat *const pFS, const uint8_t depth, const bool is_last, const lines_t lines) {
	// if we weren't able to `stat` the file in the first place, then there'll be nothing to print
	if (!isValidFS(pFS)) return;
	// set up the array that'll be used to track which tree branches need to be printed
	lines_t new_lines = {0};

	/* —— print fields ———————————————————————————————————————————————————————————————————————————————— */

	printFields(pFS); // print all "feature" fields (i.e. fields which are defined in `features.h`)

	size_t line_len = getTotalLen() + (do_icon() ? (/*icon*/ 1 + STRLEN(PRE_ICON_PAD)) : 0);

	// after the fields, print the tree stucture
	print_tree(new_lines, lines, depth, is_last, PRINT_BRANCH, &line_len);

	// before printing the name, note down the current line length, so we know where the name started
	//	`+1` so we start at the name's first char, rather than before it
	const size_t name_pos = line_len + STRLEN(PRE_NAME_PAD) + 1;

	/* ——————————————————————————————————————————————————————————————— */

	// then print the file's icon, name, and suffix
	print_icon(pFS);
	print_name(pFS, &line_len);
	print_suff(pFS, &line_len);

	/* ——————————————————————————————————————————————————————————————— */

	print_link(pFS, new_lines, depth, is_last, name_pos, &line_len); // print targets of links
	if (pFS->f != NULL) print_mount(pFS->f->mount, &line_len); // print info about mounted filesystems

	print_xattr(pFS, new_lines, depth);

	/* ——————————————————————————————————————————————————————————————— */

	// make sure that no colours leak past the end of the line
	// I'm printing `RESET` directly, and then setting the active colour, just in case the colour system's failed
	//	somewhere - cos this way, the end of the line will 100% be clear of any colour
	if (DO_COLOUR()) fputs(RESET, stdout);
	setActive(RESET_ALL);

	// finally, end this entry's output with a newline
	putchar('\n');
	// puts("│"); putspaces(line_len); puts("│");

	/* —— recurse ————————————————————————————————————————————————————————————————————————————————————— */

	// if there's no reason we shouldn't recurse
	if (!stopRecursing(pFS, depth, new_lines)) {
		// then iterate through this directory's children, and recursively print them
		for (int i = 0; i < pFS->f->child_count; i++) {
			// determine whether this is the last child, so `└─` can be printed instead of `├─`
			const bool is_last_child = (i == pFS->f->child_count - 1);
			// recurse w/ TCO - reduces risk of a stack overflow, as the compiler will optimise to reuse the stackframe
			printFile(&pFS->f->children[i], depth + 1, is_last_child, new_lines);
		}
	}

	/* —— free memory ————————————————————————————————————————————————————————————————————————————————— */

	// don't free the paths of first-order files/dirs, and paths are their names,
	//	since those paths were specifically taken from the command line arguments, which can't be freed
	if (pFS->path != pFS->name && depth != 0) efree((void*)pFS->path);	/* [free:filepath] - alloced in getPath		 */
	if (pFS->abspath != pFS->name) efree((void*)pFS->abspath);			/* [free:abs-path] - alloced in getAbsPath	 */
	if (pFS->f != NULL) efree((void*)pFS->f->children);					/* [free:children] - alloced in processDir	 */
	// `target` can't be freed earlier, since its needed by `isFSDir` in `stopRecursing`
	if (pFS->f != NULL) efree((void*)pFS->f->target);					/* [free:targinfo] - alloced in getLink		 */
	efree((void*)pFS->f);												/* [free:filestat] - alloced in processChild */
	efree((void*)pFS->s);												/* [free:fsstat]   - alloced in processChild */
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
/* —— print_suff() ————————————————————————————————————————————————————————————————————————————————————————————————— */

static inline void print_suff(const FileStat *const pFS, size_t *const line_len) {
	if (!do_suffix() || pFS->suffix == '\0') return;
	printf("%s%c", getcol(doDimFile(pFS) ? toColour(.style = G_DIM) : RESET_ALL), pFS->suffix);
	(*line_len)++;
}

/* —— printFields() ———————————————————————————————————————————————————————————————————————————————————————————————— */

#define print_field(field) if (do_##field()) print_##field(pFS);

#define print_time(type) if (do_time_t(type)) {		\
	if (do_time	   ()) print_time_raw(pFS, (type));	\
	if (do_time_str()) print_time_str(pFS, (type));	\
	if (pFS->f != NULL) efree((void*)pFS->f->times[type]); /* [free:time-info] - alloced in `parseFile` */ \
}

/* ——————————————————————————————————————————————————— */

static inline void printFields(const FileStat *const pFS) {
	print_field(inum ); print_field(dev_no	);
	print_field(mode ); print_field(mode_str);
	print_field(nlink);
	print_field(size ); print_field(size_str);

	// both the `print_[ug]id` and `print_(usr|grp)_name` functions need `f->..._name`,
	//	so we only free them after both functions have run
	print_field(uid	 ); print_field(usr_name); if (pFS->f != NULL) efree(pFS->f->usr_name);
	print_field(gid	 ); print_field(grp_name); if (pFS->f != NULL) efree(pFS->f->grp_name);

	print_field(flags); print_field(flag_str);

	print_time(A_TIME); print_time(M_TIME);
	print_time(C_TIME); print_time(B_TIME);

	print_field(git_info);
}

/* —— stopRecursing() ————————————————————————————————————————————————————————————————————————————————————————————— */

static inline bool stopRecursing(const FileStat *const pFS, const uint8_t depth, const lines_t new_lines) {
	assert(pFS->f == NULL ? pFS->err_no != 0 : true, "if `pFS->f` is NULL, `errno` should always be set");
	assert(depth + 1 < RECURSION_LIMIT, "there shouldn't be a way to ever go over the maximum recursion limit");

	return ( // stop recursing if ...
		fileError(pFS, depth, new_lines)	// the file raised an error while parsing/processing,
		|| !isFSDir(pFS)					// the file isn't a directory,
		|| (pFS->s->st_flags & SF_DATALESS)	// the file/directory is dataless,
		|| (depth) + 1 > MAX_DEPTH			// we've reached the user's chosen recursion level,
		|| dirEmpty(pFS, depth, new_lines)	// we're trying to recurse into an empty directory
	);
}

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */
