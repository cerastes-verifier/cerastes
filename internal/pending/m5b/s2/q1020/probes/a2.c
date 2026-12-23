#include <cerastes.h>
#define ID(...) __VA_ARGS__
#define T(...) int z; int
typedef int T;
int f(void) CERASTES_ENSURES(result == 1)
{
    ID(T CERASTES_CHECK(1 == 1) (y) = 1);
    return y;
}
