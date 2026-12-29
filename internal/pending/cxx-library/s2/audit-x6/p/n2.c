#include <cerastes.h>
#include <ctype.h>
#define LOWER(c) tolower((unsigned char)(c))
#if defined(LOWER)
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
