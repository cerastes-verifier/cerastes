hd='#include <cerastes.h>
#include <array>
#include <ranges>
#include <type_traits>
#include <utility>
#include <tuple>
#include <variant>
#include <functional>
#include <memory>
#include <cstdlib>
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
void ey(int); void ez();
__attribute__((noreturn)) void ex(int);
using V = std::variant<std::array<void (*)(int), 1>, std::ranges::dangling>;
#define CJ(...) std::conjunction<std::bool_constant<__VA_ARGS__>, std::allocator<long>>::value_type'
E='(V(std::to_array({&ex})).index() == 0)'
tl='int f() CERASTES_ENSURES(r, r == 1) { T t = 0; return pk(t); }
int main() { return f() == 1 ? 0 : 1; }'
raw() { printf '%s\n%s\n' "$hd" "$2" > $1.cpp; }
ty() { printf '%s\n%s\n%s\n' "$hd" "$2" "$tl" > $1.cpp; }
