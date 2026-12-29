#include <cerastes.h>
#include <ctype.h>
#define D defined
#define T toupper
#if D T
#define R 2
#else
#define R 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return R;
}
