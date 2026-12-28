#include <stdlib.h>
#include <string.h>
#if defined offsetof || defined unreachable
#error LEAK_BEFORE
#endif
#include <stddef.h>
#ifndef offsetof
#error LOST_offsetof
#endif
struct S { char c; int i; };
static_assert(offsetof(S, i) == 4, "");
ptrdiff_t d; max_align_t m; size_t z; nullptr_t np; void* q = NULL;
#error ARM_REACHED_END
