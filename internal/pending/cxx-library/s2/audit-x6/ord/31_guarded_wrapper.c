#include <cerastes.h>
#include <ctype.h>
#ifndef LOWER
#define LOWER(c) tolower((unsigned char)(c))
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
