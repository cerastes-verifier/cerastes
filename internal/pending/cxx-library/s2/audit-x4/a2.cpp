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
typedef void (*FP)(int); constexpr int g(FP const&) { return 1; } constexpr int g(FP&&) { return 0; }
int f() CERASTES_ENSURES(r, r == 1) { int a[g(*std::make_optional(ex).operator->()) + 1]; return sizeof(a) / sizeof(int) - 1; }
int main() { return f() == 1 ? 0 : 1; }
