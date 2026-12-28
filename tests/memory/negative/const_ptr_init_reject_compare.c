// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_const.c
// Pins: record 0078 item 11 (a): `q == p` with `p` a `const` pointer to a block is K's comparison, refused outside a designation
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the comparison; UNSURE: item 11 (b)'s `p == K` form is for the pointer global
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *const p = K;

int same(const int *q)
{
  return q == p;  // <- here
}
