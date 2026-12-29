#include <cerastes.h>
#include <ctype.h>
#include <string.h>
#ifdef __STRINGS_FORTIFIED
#define R 2
#else
#define R 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return R;
}
