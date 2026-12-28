// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_const.c
// Pins: record 0078 item 11 (a): the folded address is not stored into memory, as K is not
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the store
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *const p = K;

int f(void)
{
  const int *q = 0;
  const int **pp = &q;
  *pp = p;  // <- here
  return 0;
}
