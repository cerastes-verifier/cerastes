// expect: rejected cerastes-unsupported_expression @ L16
// expect: rejected cerastes-unsupported_expression @ L17
// twin: tests/scalar/constant_written_string_lengths.c
// Pins: record 0084 C3 (ii), question 2025 (Audit E, q2 and q3): a macro of a library header, stringized by a macro of the program, gives the length of
// libc++'s text, which libstdc++'s does not share (`ATOMIC_FLAG_INIT`: 8 here, 6 for both compilers). Each claim is the front end's own length, so only the
// refusal fails the test
#include <atomic>
#include <cstddef>
#include <cerastes.h>

#define S_(x) #x
#define XS(x) S_(x)

struct T { int a; int b; };

void of_offsetof() { [[maybe_unused]] char a[sizeof(XS(offsetof(T, b)))]; CERASTES_CHECK(sizeof a == 25); }  // <- here
void of_a_library_macro() { [[maybe_unused]] char a[sizeof(XS(ATOMIC_FLAG_INIT))]; CERASTES_CHECK(sizeof a == 8); }  // <- here
