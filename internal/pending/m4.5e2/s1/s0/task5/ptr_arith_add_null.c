// expect: error null-dereference @ L10
// mode: c23, c++20
// twin: tests/memory/ptr_arith_null_param.c
// Pins: 0065 item 2: p + 1 on a pointer parameter that may be null: null-dereference ("adds to p, which may be null"), the first row of a non-named base
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

int *shift(int *p)
{
  return p + 1;  // <- here
}
