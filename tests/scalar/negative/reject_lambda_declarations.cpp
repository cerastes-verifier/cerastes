// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_declaration @ L24
// twin: tests/scalar/array_bound_constant_unevaluated.cpp
// Pins: record 0020, question 1608: a lambda outside every function body is refused too, each line on its own: in an alias, in namespace-scope initializers, in a default argument, in array bounds, enumerators, `static_assert`, a template argument (`noexcept` and a member's bound are refused by their own rules)
#include <cerastes.h>
#include <type_traits>
using Alias = decltype([] {});  // <- here
int Size = sizeof([] {});  // <- here
[[maybe_unused]] constexpr int Fixed = sizeof(decltype([] {}));  // <- here
int with_default(int x = (int)sizeof([] {}));  // <- here
char Array[sizeof([] {})] = {};  // <- here
enum Sizes { One = sizeof([] {}) };  // <- here
static_assert(sizeof([] {}) == 1);  // <- here
using Constant = std::integral_constant<int, sizeof([] {})>;  // <- here
bool Quiet = noexcept([] {});  // <- here
struct Holder { char a[sizeof([] {})]; };  // <- here
