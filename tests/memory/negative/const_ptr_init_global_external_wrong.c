// expect: error check @ L15
// mode: c23
// c-only: C's external linkage: C++'s gives the pointer an unknown value
// twin: tests/memory/const_ptr_init_global_external.c
// Pins: record 0078 item 11 (b) with record 0041 item 3: the value read through a C external-linkage pointer global is K's
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 2, 3};
const int *xp = K;

int main(void)
{
  int a = xp[1];
  CERASTES_CHECK(a == 3);  // <- here
  return a - 2;
}
