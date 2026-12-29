#include <cerastes.h>
#include <xmmintrin.h>
int main(void)
    CERASTES_ENSURES(r, r == 2)
{
#ifdef _mm_shuffle_ps
    return 2;
#else
    return 1;
#endif
}
