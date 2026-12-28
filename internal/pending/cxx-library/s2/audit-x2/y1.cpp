#include <cerastes.h>
#include <memory>
#include <type_traits>
#include <utility>
__attribute__((noreturn)) void die(int);
int pk(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pk(long) CERASTES_ENSURES(r, r == 0) { return 0; }
using T = std::conjunction<std::bool_constant<__is_same(decltype(std::make_pair(::die, 0)), std::pair<void (*)(int), int>)>, std::allocator<long>>::value_type;
int f()
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
  T t = 0;
  return a[pk(t)];
}
int main() { return f() == 5 ? 0 : 1; }
