// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L29
// expect: frontend-warning deprecated_string_conv @ L24
// expect: frontend-warning deprecated_string_conv @ L25
// expect: frontend-warning deprecated_string_conv @ L26
// expect: frontend-warning deprecated_string_conv @ L27
// mode: c++20
// twin: tests/scalar/overload_string_literal.cpp
// Pins: record 0084 C8, question 2038 (B), re-read B2 (B3): a string literal where an overload has a pointer to a non-`const` character type: the front end and g++ 16 take it for `char *`, clang 21 ranks that conversion last and takes `bool`, so that
// `g("ab")` was verified as 1 where clang's binary returns 4. Refused under parentheses, joined to another literal and behind a macro of the program too, and under a cast or an
// addition: over `char *` and `const char *`, where every compiler agrees, a cast to `const char *` or `+ 1` is refused with the rule (it is the one that g++ takes for `char *` over `char *` and `bool`)
#include <cerastes.h>
#define TEXT "ab"

int g(char*) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(bool) CERASTES_ENSURES(r, r == 4) { return 4; }
int h(char*) CERASTES_ENSURES(r, r == 1) { return 1; }
int h(const char*) CERASTES_ENSURES(r, r == 4) { return 4; }

int of_a_literal() CERASTES_ENSURES(r, r == 1) { return g("ab"); }  // <- 1
int of_parentheses() CERASTES_ENSURES(r, r == 1) { return g(("ab")); }  // <- 2
int of_joined_literals() CERASTES_ENSURES(r, r == 1) { return g("a" "b"); }  // <- 3
int of_a_macro() CERASTES_ENSURES(r, r == 1) { return g(TEXT); }  // <- 4
int of_a_cast() CERASTES_ENSURES(r, r == 4) { return h((const char*)"ab"); }  // <- 5
int of_an_addition() CERASTES_ENSURES(r, r == 4) { return h("ab" + 1); }  // <- 6
