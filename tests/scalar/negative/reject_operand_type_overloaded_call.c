// expect: rejected cerastes-unsupported_expression @ L10
// expect: rejected cerastes-unsupported_expression @ L11
// c-only: `<tgmath.h>`'s overloadable functions and `_Generic` are C
// twin: tests/scalar/sizeof_operand_types_c.c
// Pins: record 0084 C7 (vi) (re-read T2: T2-5): a call under `__typeof__` of a function that is overloadable picks its type by its argument, which the list does not judge: `sqrt` of `<tgmath.h>` over question 2026's operand was verified with 4, the
// binaries of gcc 16 and clang 21 return 16, and so with the other spelling of that null arm
#include <cerastes.h>
#include <tgmath.h>

unsigned long over_the_operand_of_2026(int a, int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(__typeof__(sqrt(_Generic((1 ? (void*)(0 && a) : p), int*: 1.0f, default: 1.0L)))); }  // <- here
unsigned long over_the_other_spelling(int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(__typeof__(sqrt(_Generic((1 ? (void*)((void)0, 0) : p), int*: 1.0f, default: 1.0L)))); }  // <- here
