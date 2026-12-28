#include <cerastes.h>
#include <ctype.h>
#define DEF defined
#define N toupper
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if DEF N
    return 2;
#else
    return 1;
#endif
}
