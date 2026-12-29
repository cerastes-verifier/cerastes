#include <cerastes.h>
#include <immintrin.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef _xgetbv
    return 2;
#else
    return 1;
#endif
}
