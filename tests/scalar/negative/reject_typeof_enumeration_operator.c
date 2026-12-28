// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L23
// c-only: in C++ an operator over an unscoped enumeration has an integer type for all three
// twin: tests/scalar/sizeof_operand_types.c
// Pins: record 0084 C7 (iii), question 2026: in C, under `__typeof__` and in a deduced type, an operator whose own type is an enumeration is refused, and so is an enumerator of an enumeration with a fixed type: the
// front end keeps the enumeration through them, both compilers have its integer type. Each claim is the value of all three, so only the refusal fails the test
#include <cerastes.h>

enum color { red, green };
enum fixed : unsigned char { low = 1 };

int of_a_negation_under_typeof(void) CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] enum color c = green; [[maybe_unused]] __typeof__(-c) x = 0; return sizeof x; }  // <- here
int of_a_shift_under_typeof(void) CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] enum color c = green; [[maybe_unused]] __typeof__(c << 1) x = 0; return sizeof x; }  // <- here
int of_a_unary_plus_under_typeof(void) CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] enum color c = green; [[maybe_unused]] __typeof__(+c) x = 0; return sizeof x; }  // <- here
int of_a_complement_under_typeof(void) CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] enum color c = green; [[maybe_unused]] __typeof__(~c) x = 0; return sizeof x; }  // <- here
int of_a_conditional_under_typeof(int n) CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] enum color c = green; [[maybe_unused]] __typeof__(n ? c : c) x = 0; return sizeof x; }  // <- here
int of_a_deduced_fixed_enumerator(void) CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] auto x = low; return sizeof x; }  // <- here
int of_a_fixed_enumerator_under_typeof(void) CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] __typeof__(low) x = low; return sizeof x; }  // <- here
