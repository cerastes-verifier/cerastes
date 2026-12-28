#include <stdlib.h>
#include <string.h>
#if defined offsetof || defined unreachable
#error LEAK_BEFORE
#endif
size_t z0; void* q0 = NULL;
#include <stddef.h>
#ifndef offsetof
#error LOST_offsetof
#endif
#ifndef unreachable
#error LOST_unreachable
#endif
struct S { char c; int i; };
_Static_assert(offsetof(struct S, i) == 4, "");
ptrdiff_t d; max_align_t m; size_t z; void* q = NULL; wchar_t w;
#error ARM_REACHED_END
