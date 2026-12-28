#include <cerastes.h>
#include <string>
#include <tuple>
#include <type_traits>
namespace n { int f(int k) CERASTES_ENSURES(r, r == k) { return k; } }
int main() CERASTES_ENSURES(r, r == 0)
{
    int x = 0;
    if (sizeof(std::tuple_element_t<(sizeof(std::string) == 24), std::tuple<long, int, std::integral_constant<bool, n::f < n::f>>>{}) == 8) { x = 7; }
    return x;
}
