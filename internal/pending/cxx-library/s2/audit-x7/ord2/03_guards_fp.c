#include <cerastes.h>
#include <float.h>
#include <math.h>
#ifdef INFINITY
#define HAVE_INF 1
#endif
#ifdef NAN
#define HAVE_NAN 1
#endif
#if DBL_MANT_DIG == 53 && FLT_RADIX == 2
#define IEEE 1
#endif
#ifdef DBL_DECIMAL_DIG
#define DIG DBL_DECIMAL_DIG
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return IEEE;
}
