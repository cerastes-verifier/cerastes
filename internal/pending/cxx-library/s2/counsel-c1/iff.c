#include <cerastes.h>
#include <limits.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if CAT(SHRT_MAX, 0) == 327670
    return 1;
#else
    return 2;
#endif
}
