#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <limits.h>
#ifndef NULL
#define NULL ((void*)0)
#endif
#ifndef offsetof
#define offsetof(T, m) 0
#endif
#ifndef UINT32_C
#define UINT32_C(x) x##u
#endif
#ifndef EOF
#define EOF (-1)
#endif
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#ifndef SIZE_MAX
#define SIZE_MAX ((size_t)-1)
#endif
#ifndef CHAR_BIT
#define CHAR_BIT 8
#endif
#ifndef INT64_MAX
#define INT64_MAX 9223372036854775807LL
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CHAR_BIT == 8;
}
