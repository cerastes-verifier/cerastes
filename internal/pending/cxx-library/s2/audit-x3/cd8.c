#include <cerastes.h>
#include <ctype.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef to\
upper
    return 2;
#else
    return 1;
#endif
}
