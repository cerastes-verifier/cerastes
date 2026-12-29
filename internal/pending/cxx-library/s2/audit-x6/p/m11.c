#include <cerastes.h>
#include <ctype.h>
#if !defined toupper || 0
#undef R
#define R 1
#else
#define R 2
#endif
#if 0
#define R 2
#else
#define R 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return R;
}
