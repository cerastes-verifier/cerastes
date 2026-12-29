#include <cerastes.h>
#include <xmmintrin.h>
int main(void)
    CERASTES_ENSURES(r, r == 3)
{
    __typeof__(_MM_EXCEPT_INVALID) x = 3000000000u;
    return (int)(x / 1000000000);
}
