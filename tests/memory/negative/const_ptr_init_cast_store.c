// expect: error permission @ L14
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_cast.c
// Pins: record 0078 items 3 and 11: a store through a pointer global whose initializer's cast dropped `const`
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: permission at the store
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static int *gp = (int *)K;

int main(void)
{
  gp[1] = 5;  // <- here
  return 0;
}
