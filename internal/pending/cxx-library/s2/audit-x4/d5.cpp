#include <cerastes.h>
#include <array>
#include <cstdlib>
#include <ranges>
#include <type_traits>
#include <variant>
int pk(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pk(long) CERASTES_ENSURES(r, r == 0) { return 0; }
using V = std::variant<std::array<void (*)() noexcept, 1>, std::ranges::dangling>;
using T = std::conjunction<std::bool_constant<V(std::to_array({&std::abort})).index() == 0>, std::allocator<long>>::value_type;
int f()
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
  T t = 0;
  return a[pk(t)];
}
int main() { return f() == 5 ? 0 : 1; }
