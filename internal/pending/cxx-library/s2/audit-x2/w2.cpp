#include <cerastes.h>
#include <type_traits>
#include <functional>
#include <utility>
#include <tuple>
#include <vector>
#include <cstdlib>
__attribute__((noreturn)) void ex(int);
void ey(int);
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
using T = std::conjunction<std::bool_constant<__is_same(decltype(std::make_pair(::ex, 0)), std::pair<void (*)(int), int>)>, std::allocator<long>>::value_type;
int f() CERASTES_ENSURES(r, r == 1) { T t = 0; return pk(t); }
int main() { return f() == 1 ? 0 : 1; }
