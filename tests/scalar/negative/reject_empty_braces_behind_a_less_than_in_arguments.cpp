// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L34
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// verify-options: --stdlib=libc++
// Pins: record 0084 C7 (v) (3), tied to libc++ because with libstdc++ the encoder refuses two of its types first: which `<` begins template arguments is never guessed (re-reads Z3 and Z4, verified wrongly): a less-than behind a function's name, or behind the address of a label named like a class template, inside a template's arguments was taken for the beginning of arguments, so that the class template inside the arguments vouched for the computed alias around them, or the function or label itself passed for a class template of its name (`std::plus`, `std::pair`). Each function claims the value that the front end computes, `std::string` of libc++; with
// libstdc++ `std::string` has another size, another type stands there, and g++ and clang++ return 1, 2, 7, 2, 8, 1 and 2. Only the refusal fails the test
#include <cerastes.h>
#include <functional>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

namespace n
{
int f(int k) CERASTES_ENSURES(r, r == k) { return k; }
int plus(int k) CERASTES_ENSURES(r, r == k) { return k; }
int pair(int k) CERASTES_ENSURES(r, r == k) { return k; }
}
int g(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long) CERASTES_ENSURES(r, r == 2) { return 2; }

int under_sizeof() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, std::integral_constant<bool, n::f < n::f>>{}); }  // <- 1
int picks_an_overload() CERASTES_ENSURES(r, r == 1) { return g((std::tuple_element_t<(sizeof(std::string) == 24), std::tuple<long, int, std::integral_constant<bool, n::f < n::f>>>{})); }  // <- 2
int in_a_condition() CERASTES_ENSURES(r, r == 0) { int x = 0; if (sizeof(std::tuple_element_t<(sizeof(std::string) == 24), std::tuple<long, int, std::integral_constant<bool, n::f < n::f>>>{}) == 8) { x = 7; } return x; }  // <- 3
int a_function_named_like_a_class_template() CERASTES_ENSURES(r, r == 1) { return g((std::conditional_t<n::plus < n::plus || (sizeof(std::string) == 24), int, long>{/**/})); }  // <- 4
int with_two_of_them_under_sizeof() CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::conditional_t<n::pair != n::pair || n::pair < n::pair || (sizeof(std::string) == 24), int, long>{}); }  // <- 5
int behind_a_labels_address_under_sizeof() CERASTES_ENSURES(r, r == 4) { goto pair; pair: return (int)sizeof(std::conditional_t<(sizeof(std::string) == 24), int, std::integral_constant<bool, sizeof &&pair < 5>>{}); }  // <- 6
int behind_a_labels_address() CERASTES_ENSURES(r, r == 1) { goto pair; pair: return g((std::conditional_t<sizeof &&pair < 5 || (sizeof(std::string) == 24), int, long>{})); }  // <- 7
