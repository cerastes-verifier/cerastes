#include <cerastes.h>
#include <limits.h>
#define C2(a, b) a##b
#define CAT(a,b) C2(a,b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef NOPE
    return 3;
#elif CAT(SHRT_MAX, 0) == 327670
    return 1;
#else
    return 2;
#endif
}
