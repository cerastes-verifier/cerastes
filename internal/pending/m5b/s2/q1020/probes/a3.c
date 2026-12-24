#include <cerastes.h>
#define ID(...) __VA_ARGS__
#define F(...) (__COUNTER__ + 0 * f2(__VA_ARGS__))
int f(int F) CERASTES_ENSURES(result == 1);
int f(int F)
{
    ID(int F CERASTES_CHECK(1) (void));
    return 1;
}
