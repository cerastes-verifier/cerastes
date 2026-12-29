// expect: rejected cerastes-unsupported_expression @ L9
// c-only: `__auto_type`, `(void*)` null arms
// twin: tests/scalar/sizeof_operand_types_c.c
// Pins: record 0084 C7 "A deduced type" (Audit T, B2's control): where the declaration is evaluated, here in dead code, the encoder judges what it deduces: an `int *` for the front end, `void *` for gcc and clang (refused before this rule too, record 0084 C1 (a))
#include <cerastes.h>

unsigned long of_an_evaluated_auto_type(int* p) CERASTES_ENSURES(r, r == 4) {
  if (0) {
    [[maybe_unused]] __auto_type t = (1 ? (void*)((void)0, 0) : p);  // <- here
    return sizeof(*t);
  }
  return 4;
}
