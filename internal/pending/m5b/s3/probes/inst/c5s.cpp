#include <cerastes.h>
#include <type_traits>
struct B;
struct D;
int k(int a) CERASTES_REQUIRES(a > 0 || std::is_convertible<D*, B*>::value);
struct B { int b; };
struct D : B { int d; };
int g() CERASTES_ENSURES(result == 0)
{
    if (std::is_convertible<D*, B*>::value)
    {
        return 1;
    }
    return 0;
}
static_assert(std::is_convertible_v<D*, B*>);
