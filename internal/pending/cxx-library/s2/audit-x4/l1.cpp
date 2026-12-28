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
typedef void (*FP)(int); int g(FP const&); long g(FP&&);
int f() CERASTES_ENSURES(r, r == 1) { return sizeof std::get<(1 > 2)>(std::make_tuple(g(*std::make_optional(ex).operator->()))) / 4; }
int main() { return f() == 1 ? 0 : 1; }
