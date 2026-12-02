// expect: error lifetime @ L11
// expect: error null-dereference @ L11
// mode: c23, c++20
// twin: tests/memory/ptr_arith_null_param.c
// Pins: 0065 item 2: p + 1 on a pointer parameter that may be null: null-dereference ("adds to p, which may be null"), the first row of a non-named base (a parameter with no contract also fails lifetime at the same line: the row order is lifetime, then null, as for &p[i]; the first run, question 160)
// Pre-registered from record 0065 item 2, before any run
#include <cerastes.h>

int *shift(int *p)
{
  return p + 1;  // <- here
}
