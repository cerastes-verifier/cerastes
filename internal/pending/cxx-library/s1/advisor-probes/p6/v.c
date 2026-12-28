#include <vlibc/stdlib.h>
#include <vlibc/string.h>
#if defined offsetof || defined unreachable
#error LEAK_BEFORE
#endif
size_t z0; void* q0 = NULL;
#include <stddef.h>
#ifndef offsetof
#error LOST_offsetof
#endif
struct S { char c; int i; };
_Static_assert(offsetof(struct S, i) == 4, "");
ptrdiff_t d; max_align_t m; size_t z; void* q = NULL; wchar_t w;
#if defined __STDC_VERSION__ && __STDC_VERSION__ >= 202311L && !defined __cplusplus
#ifndef unreachable
#error LOST_unreachable
#endif
#endif
#error ARM_REACHED_END
