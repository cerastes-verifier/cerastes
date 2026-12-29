#include <cerastes.h>
#define CR4_BITS(X) X(TSC, 2) X(DE, 3) X(PSE, 4) X(PAE, 5)
#define DEF_BIT(n, b) bit_##n = 1 << b,
enum { CR4_BITS(DEF_BIT) bit_end };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return bit_PSE == 16;
}
