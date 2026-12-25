// expect: rejected cerastes-unsupported_annotation @ tests/memory/headers/static_header_function_type.h:L17
// mode: c23, c++20
// twin: tests/memory/static_header_own_tick.c
// Pins: record 0076 item 8, question 841: a header's `static inline` function in the contract of a function type
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include "../headers/static_header_function_type.h"

void use(setter_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  struct s x = {0};
  f(&x);
  CERASTES_CHECK(x.cb == inc);
}
