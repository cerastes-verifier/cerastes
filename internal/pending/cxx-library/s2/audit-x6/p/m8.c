#include <cerastes.h>
#include <ctype.h>
#include <stdlib.h>
#ifdef _BITS_STDLIB_BSEARCH_H
#define R 2
#else
#define R 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return R;
}
