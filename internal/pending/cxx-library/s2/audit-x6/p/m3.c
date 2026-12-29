#include <cerastes.h>
#include <ctype.h>
#define T toupper
#define D(x) defined x
#define G(x) D(x)
#if G(T)
#define R 2
#else
#define R 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return R;
}
