// expect: rejected cerastes-unsupported_expression @ L9
// expect: rejected cerastes-unsupported_expression @ L10
// c-only: a `u8` string's elements are `unsigned char` for gcc 16 and clang 21 in C23; C++ has `char8_t` for all three
// twin: tests/scalar/sizeof_operand_types_c.c
// Pins: record 0084 C7 (i), question 2026: the element of a `u8` string is `char` for the front end and `unsigned char` for both compilers, so `__typeof__(*u8"a") x = -1;` is refused. Before it, the
// program verified with -1 and its binaries returned 1
#include <cerastes.h>

int of_a_u8_element(void) CERASTES_ENSURES(r, r == -1) { __typeof__(*u8"a") x = -1; if (x < 0) { return -1; } return 1; }  // <- here
int of_a_u8_index(void) CERASTES_ENSURES(r, r == -1) { __typeof__(u8"a"[0]) x = -1; if (x < 0) { return -1; } return 1; }  // <- here
