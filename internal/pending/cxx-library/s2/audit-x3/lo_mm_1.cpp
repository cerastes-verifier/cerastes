#include <cerastes.h>
#include <xmmintrin.h>
int main()
    CERASTES_ENSURES(r, r == 1)
{
#ifdef _mm_prefetch
    return 2;
#else
    return 1;
#endif
}
