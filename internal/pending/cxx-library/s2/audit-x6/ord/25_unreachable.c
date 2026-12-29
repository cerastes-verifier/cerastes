#include <cerastes.h>
#include <stddef.h>
#ifndef unreachable
#define unreachable() __builtin_unreachable()
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
