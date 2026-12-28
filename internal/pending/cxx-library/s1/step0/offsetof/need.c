#define __need_size_t
#define __need_NULL
#include <stddef.h>
size_t s; void *p = NULL;
#if defined offsetof || defined unreachable
#error leaks
#endif
