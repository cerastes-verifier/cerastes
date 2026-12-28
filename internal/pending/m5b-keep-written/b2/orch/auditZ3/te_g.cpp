#include <cerastes.h>
#include <string>
#include <tuple>
#include <type_traits>
namespace n { int f(int k) CERASTES_ENSURES(r, r == k) { return k; } }
int g(int k) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long k) CERASTES_ENSURES(r, r == 2) { return 2; }
int main() CERASTES_ENSURES(r, r == 1)
{
    return g((std::tuple_element_t<(sizeof(std::string) == 24), std::tuple<long, int, std::integral_constant<bool, n::f < n::f>>>{}));
}
