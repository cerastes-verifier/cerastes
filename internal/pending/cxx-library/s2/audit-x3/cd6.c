#include <cerastes.h>
#include <ctype.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if 0
#elifdef toupper
    return 2;
#else
    return 1;
#endif
}
