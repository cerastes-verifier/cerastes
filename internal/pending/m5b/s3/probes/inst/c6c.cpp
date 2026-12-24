#include <cerastes.h>
#include <type_traits>
struct B;
struct D;
int k(int a) CERASTES_REQUIRES(a > 0 || std::is_convertible_v<D*, B*>);
struct B { int b; };
struct D : B { int d; };
int g() CERASTES_ENSURES(r, r == 0)
{
    if (std::is_convertible_v<D*, B*>)
    {
        return 1;
    }
    return 0;
}
int main() { return g(); }
static_assert(std::is_convertible_v<D*, B*>);
