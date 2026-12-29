#include <cerastes.h>
#include <math.h>
#include <float.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#ifndef NAN
#error "nan"
#endif
#ifdef FP_FAST_FMA
#endif
#if DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024
#endif
#undef isnan
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
