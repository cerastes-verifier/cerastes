#include <cerastes.h>
#include <ctype.h>
#define CAT2(a, b) a##b
#if defined(CAT2(tou, pper))
#define R 2
#else
#define R 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return R;
}
