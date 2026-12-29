#include <cerastes.h>
#include <ctype.h>
#define DEF defined
#define HAS DEF toupper
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if HAS
    return 2;
#else
    return 1;
#endif
}
