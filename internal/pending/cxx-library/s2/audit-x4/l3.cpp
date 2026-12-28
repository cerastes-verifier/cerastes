#include <array>
#include <ranges>
#include <cerastes.h>
#include <type_traits>
#include <optional>
#include <utility>
#include <tuple>
#include <variant>
#include <any>
#include <functional>
#include <memory>
#include <cstdlib>
int pk(int) CERASTES_ENSURES(r, r == 0) { return 0; }
int pk(long) CERASTES_ENSURES(r, r == 1) { return 1; }
void ey(int); void ez();
__attribute__((noreturn)) void ex(int);
typedef char A[sizeof std::get<(1 > 2)>(std::tuple<std::array<char, std::variant<std::array<void (*)(int), 1>, std::ranges::dangling>(std::to_array({&ex})).index() + 1>>{})];
int f() CERASTES_ENSURES(r, r == 1) { return sizeof(A); }
int main() { return f() == 1 ? 0 : 1; }
