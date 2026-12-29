#include <cerastes.h>
#include <float.h>
#ifdef FLT_ROUNDS
#endif
#if FLT_RADIX != 2
#error "radix"
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
