// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L24
// c-only: `NULL` is `__null` in C++, with another length, and the `.cpp` file has the C++ forms
// twin: tests/scalar/constant_written_string_lengths.c
// Pins: record 0084 C3 (ii), question 2025 (Audit E, q1): the length of a string that a system header's macro makes, alone or stringized by a macro of the
// program, is that header's text's, which the compilers' may not share (`NULL` is 12 for gcc 16 and 11 for the front end and clang 21). Each claim is the front
// end's own length, so only the refusal fails the test
#include <inttypes.h>
#include <stddef.h>
#include <cerastes.h>

#define S_(x) #x
#define XS(x) S_(x)
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)

void of_null(void) { [[maybe_unused]] char a[sizeof(XS(NULL))]; CERASTES_CHECK(sizeof a == 11); }  // <- here
void of_a_global(void) { [[maybe_unused]] static char a[sizeof(XS(NULL))]; CERASTES_CHECK(sizeof a == 11); }  // <- here
void of_a_system_literal(void) { [[maybe_unused]] char a[sizeof(PRId64)]; CERASTES_CHECK(sizeof a == 3); }  // <- here
void of_a_system_literal_beside(void) { [[maybe_unused]] char a[sizeof("x" PRId64 "y")]; CERASTES_CHECK(sizeof a == 5); }  // <- here
void of_null_handed_on(void) { [[maybe_unused]] char a[sizeof(XSTR(NULL))]; CERASTES_CHECK(sizeof a == 11); }  // <- here
