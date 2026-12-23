#include <cerastes.h>
#define BLOCK(...) __VA_ARGS__ __VA_OPT__(; x = 2;)
int h3(void) CERASTES_ENSURES(r, r == 2)
{
    int x = 1;
    BLOCK(CERASTES_CHECK(x == 1))
    return x;
}
