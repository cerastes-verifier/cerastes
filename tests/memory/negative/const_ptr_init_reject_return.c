// expect: rejected cerastes-unsupported_expression @ L14
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_const.c
// Pins: record 0078 item 11 (a): a `const` pointer that folds to a block is not returned, as K is not
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: rejected cerastes-unsupported_expression at the return (as `const_array_reject_return_decay.c`)
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *const p = K;

const int *get(void)
{
  return p;  // <- here
}
