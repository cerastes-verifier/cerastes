#include <cerastes.h>
#include <limits.h>
#define P(x, ...) 1 ## __VA_OPT__(x)
#define P2(...) __VA_OPT__(1) ## __VA_ARGS__
#define Q(x) P2(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return Q(SHRT_MAX) == 132767;
}
