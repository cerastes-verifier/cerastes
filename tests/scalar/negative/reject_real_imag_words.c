// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L23
// expect: frontend-warning real_and_imag_applied_to_real_value @ L19
// expect: frontend-warning real_and_imag_applied_to_real_value @ L20
// expect: frontend-warning real_and_imag_applied_to_real_value @ L21
// expect: frontend-warning real_and_imag_applied_to_real_value @ L22
// expect: frontend-warning real_and_imag_applied_to_real_value @ L23
// c-only: the C spellings, `__typeof__` among them
// twin: tests/scalar/real_word_longer_name.c
// Pins: record 0084 C6, question 2034: the four words are refused in verified C too: in a value, under `__typeof__`, by a paste and through a program macro
#include <cerastes.h>

#define IM __imag
#define PASTE(a, b) a##b

int of_a_typeof(void) CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] int x = 1; __typeof__(__real__ x) y = x; return y; }  // <- here
int of_a_value(void) CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] int x = 1; int y = __real__ x; return y; }  // <- here
int of_an_imaginary_part(void) CERASTES_ENSURES(r, r == 0) { [[maybe_unused]] int x = 1; int y = __imag__ x; return y; }  // <- here
int of_a_paste(void) CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] int x = 1; int y = PASTE(__re, al) x; return y; }  // <- here
int of_a_macro(void) CERASTES_ENSURES(r, r == 0) { [[maybe_unused]] int x = 1; int y = IM x; return y; }  // <- here
