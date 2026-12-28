// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L31
// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L34
// expect: frontend-warning real_and_imag_applied_to_real_value @ L27
// expect: frontend-warning real_and_imag_applied_to_real_value @ L28
// expect: frontend-warning real_and_imag_applied_to_real_value @ L29
// expect: frontend-warning real_and_imag_applied_to_real_value @ L30
// expect: frontend-warning real_and_imag_applied_to_real_value @ L31
// expect: frontend-warning real_and_imag_applied_to_real_value @ L32
// expect: frontend-warning real_and_imag_applied_to_real_value @ L33
// expect: frontend-warning real_and_imag_applied_to_real_value @ L34
// twin: tests/scalar/real_word_longer_name.c
// Pins: record 0084 C6, question 2034: `__real__`, `__real`, `__imag__` and `__imag` are refused in verified code. Over an operand that is not complex the front end drops the word, and for g++ and clang++
// `__real__ x` is no plain name, so that `decltype(__real__ x) y = x;` is a reference there and an `int` here: the program verified with 1 and its binaries return 5. Each claim is the front end's own
#include <cerastes.h>

struct S { int m; };

#define RE __real__
#define PASTE(a, b) a##b

int of_a_name() CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] int x = 1; [[maybe_unused]] decltype(__real__ x) y = x; y = 5; return x; }  // <- here
int of_a_member() CERASTES_ENSURES(r, r == 1) { S s = {1}; [[maybe_unused]] decltype(__real s.m) y = s.m; y = 5; return s.m; }  // <- here
int of_a_deduced_type() CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] int x = 1; [[maybe_unused]] decltype(auto) y = __real__ x; y = 5; return x; }  // <- here
int of_a_value() CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] int x = 1; int y = __real__ x; return y; }  // <- here
int of_an_imaginary_part() CERASTES_ENSURES(r, r == 0) { [[maybe_unused]] int x = 1; int y = __imag__ x; return y; }  // <- here
int of_the_short_imaginary_word() CERASTES_ENSURES(r, r == 0) { [[maybe_unused]] int x = 1; int y = __imag x; return y; }  // <- here
int of_a_paste() CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] int x = 1; int y = PASTE(__re, al__) x; return y; }  // <- here
int of_a_macro() CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] int x = 1; int y = RE x; return y; }  // <- here
