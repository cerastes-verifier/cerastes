// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L34
// expect: rejected cerastes-unsupported_expression @ L35
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L37
// mode: c23, c++20
// twin: tests/scalar/constant_written_string_lengths.c
// Pins: record 0084 C3 (ii), question 2025, the case with the program's own macros only: the front end counts the white space of a stringized argument
// otherwise than gcc 16 and clang 21 where a macro inside it expands to nothing (`XS(+EMPTY +)` is 3 here and 4 for both). Each claim is the front end's own
// length, so only the refusal fails the test. The last two are the variadic chain: with an empty macro inside, and with `, ##__VA_ARGS__` (refused although the
// compilers agree on its length)
#include <cerastes.h>

#define S_(x) #x
#define XS(x) S_(x)
#define SV_(...) #__VA_ARGS__
#define XV(...) SV_(__VA_ARGS__)
#define EMPTY
#define F(x) x
#define H(x) (x)
#define LS(x)  x  y
#define GV(a, ...) a, ##__VA_ARGS__
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)
#define XG(a, ...) STR(a, ##__VA_ARGS__)

void of_a_gap(void) { [[maybe_unused]] char a[sizeof(XS(+EMPTY +))]; CERASTES_CHECK(sizeof a == 3); }  // <- here
void of_a_parenthesis(void) { [[maybe_unused]] char a[sizeof(XS((EMPTY a)))]; CERASTES_CHECK(sizeof a == 4); }  // <- here
void of_a_macro_argument(void) { [[maybe_unused]] char a[sizeof(XS(F(a EMPTY)b))]; CERASTES_CHECK(sizeof a == 3); }  // <- here
void of_two_gaps(void) { [[maybe_unused]] char a[sizeof(XS(H(EMPTY a EMPTY)))]; CERASTES_CHECK(sizeof a == 4); }  // <- here
void of_an_empty_argument(void) { [[maybe_unused]] char a[sizeof(XS((LS())))]; CERASTES_CHECK(sizeof a == 4); }  // <- here
void of_variadic(void) { [[maybe_unused]] char a[sizeof(XV(GV(a, b)))]; CERASTES_CHECK(sizeof a == 4); }  // <- here
void of_a_variadic_gap(void) { [[maybe_unused]] char a[sizeof(XSTR(+EMPTY +))]; CERASTES_CHECK(sizeof a == 3); }  // <- here
void of_a_comma_paste(void) { [[maybe_unused]] char a[sizeof(XG(p, q))]; CERASTES_CHECK(sizeof a == 5); }  // <- here
