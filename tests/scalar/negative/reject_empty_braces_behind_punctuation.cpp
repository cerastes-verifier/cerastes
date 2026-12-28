// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L26
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// Pins: record 0084 C7 (v), the check behind the macro expansion: parentheses, an outer brace, a comment, a line splice or a digraph do not hide the type that stands in front of empty braces. The front end takes `int` for the alias template's result and picks
// `g(int)`, as each function claims; with libstdc++ `std::string` has another size, the result is `long`, and g++ and clang++ return 2. Only the refusal fails the test
#include <cerastes.h>
#include <string>
#include <type_traits>

typedef int T;

int g(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long) CERASTES_ENSURES(r, r == 2) { return 2; }

int in_parentheses() CERASTES_ENSURES(r, r == 1) { return g((std::conditional_t<(sizeof(std::string) == 24), int, long>{})); }  // <- 1
int in_an_outer_brace() CERASTES_ENSURES(r, r == 1) { return g({std::conditional_t<(sizeof(std::string) == 24), int, long>{}}); }  // <- 2
int with_a_comment_inside_the_braces() CERASTES_ENSURES(r, r == 1) { return g(std::conditional_t<(sizeof(std::string) == 24), int, long>{/**/}); }  // <- 3
int with_a_comment_between_name_and_braces() CERASTES_ENSURES(r, r == 1) { return g(std::conditional_t<(sizeof(std::string) == 24), int, long>  // <- 4 ::T
{}); }
int with_a_splice_inside_the_braces() CERASTES_ENSURES(r, r == 1) /* <- 5 */ { return g(std::conditional_t<(sizeof(std::string) == 24), int, long>{\
}); }
int with_a_digraph_pair() CERASTES_ENSURES(r, r == 1) { return g(std::conditional_t<(sizeof(std::string) == 24), int, long><%%>); }  // <- 6
