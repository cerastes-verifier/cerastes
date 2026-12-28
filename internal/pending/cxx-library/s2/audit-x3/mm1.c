#include <cerastes.h>
#include <immintrin.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if _MM_CMPINT_GE == 0
    return 1;
#else
    return 2;
#endif
}
