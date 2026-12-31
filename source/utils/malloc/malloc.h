/// @file utils/malloc.h

#ifndef UTILS__MALLOC_H_
#define UTILS__MALLOC_H_

#include <stdlib.h>

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#ifdef DEBUG_MODE
#	define DEBUG_ARGS	, const char *const file, const char *const func, const int line
#	define DEBUG_PASSED	,					file,					func,			line
#	define DEBUG_PARAMS	,				  __FILE__,				  __func__,		  __LINE__
#else
#	define DEBUG_ARGS
#	define DEBUG_PARAMS
#	define DEBUG_PASSED
#endif

void  e__free(void *ptr DEBUG_ARGS);
void* e__malloc(size_t size DEBUG_ARGS);
void* e__strdup(const char *str DEBUG_ARGS);
void* e__calloc(size_t count, size_t size DEBUG_ARGS);
void* e__realloc(void *ptr, size_t size DEBUG_ARGS);

#define efree(ptr)				e__free((void*)(ptr) DEBUG_PARAMS)
#define estrdup(str)			e__strdup((str) DEBUG_PARAMS)
#define emalloc(size)			e__malloc((size) DEBUG_PARAMS)
#define ecalloc(num, size)		e__calloc((num), (size) DEBUG_PARAMS)
#define erealloc(ptr, size)		e__realloc((ptr), (size) DEBUG_PARAMS)

/* —————————————————————————————————————————————————————————— *///

/** @brief Approximately multiplies a number by 1.5, in place. */
#define MULT_BY_1_5(var) \
	((var) += (var) <= 1 ? 1 : (var) >> 1)

/** @brief Approximately multiplies a number by 1.5, and returns the result. */
#define TIMES_1_5(var) \
	((var) + ((var) <= 1 ? 1 : (var) >> 1))

/** @brief Approximately multiplies a number by 1.5, in place. If the number is <= 1, then set it to `default` */
#define MULT_BY_1_5_DEFAULT(var, default) \
	((var) = ((var) <= 1 ? (default) : ((var) + ((var) >> 1))))

/* —————————————————————————————————————————————————————————— */

/** @brief Reallocate new memory for `array`, and adjust `alloc` to the number of items that have been allocated. */
#define REALLOC_FOR(array, count, alloc) do {		\
	if ((count) + 1 > (alloc)) {					\
		(array) = erealloc((array),					\
			MULT_BY_1_5(alloc) * sizeof((array)[0])	\
		);											\
	}												\
} while (0)

/* —————————————————————————————————————————————————————————— */

#ifdef DEBUG_MODE
	void checkMemLeak(void);
	void e__alloced(void *ptr DEBUG_ARGS);
#	define alloced(ptr) e__alloced(ptr DEBUG_PARAMS)
#else
#	define checkMemLeak()
#	define alloced(ptr) (void)ptr
#endif

/* ————————————————————————————————————————————————————————————————————————————————————————————————————————————————— */

#endif /* !UTILS__MALLOC_H_ */
