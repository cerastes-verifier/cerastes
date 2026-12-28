#include <cerastes.h>
#include <x86intrin.h>
int main(void)
    CERASTES_ENSURES(r, r == 2)
{
#ifdef _andn_u32
    return 2;
#else
    return 1;
#endif
}
