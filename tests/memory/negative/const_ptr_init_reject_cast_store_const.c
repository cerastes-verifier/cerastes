// expect: rejected cerastes-unsupported_expression @ L15
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_cast.c
// Pins: record 0078 items 3 and 11: a store through a `const` pointer (which stands for K) whose initializer's cast dropped `const`
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: permission at the store; UNSURE: a direct store through `cp` may be refused before the lowering (record 0075 item 11)
// Corrected after the first run of the built code: a direct store through `cp` is refused before the lowering (record 0078 item 13)
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int *const cp = (int *)K;

int main(void)
{
  *cp = 1;  // <- here
  return 0;
}
