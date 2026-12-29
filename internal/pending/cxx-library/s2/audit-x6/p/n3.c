#include <cerastes.h>
#include <ctype.h>
#define LOWER(c) tolower((unsigned char)(c))
#if FEATURE
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
