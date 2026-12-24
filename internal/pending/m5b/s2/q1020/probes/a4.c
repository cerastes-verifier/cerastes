#include <cerastes.h>
#define ID(...) __VA_ARGS__
#define S(...) r = 2;
int f(void) CERASTES_ENSURES(result == 1)
{
    int r = 1;
    ID(goto S; S: CERASTES_CHECK(r == 1) (void)0;)
    return r;
}
