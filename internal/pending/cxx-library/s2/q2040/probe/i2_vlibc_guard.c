#include <cerastes.h>
#include <stdlib.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef VLIBC_STDLIB_H
    return 1;
#else
    return 2;
#endif
}
