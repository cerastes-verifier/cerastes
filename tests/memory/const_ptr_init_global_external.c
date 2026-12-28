// expect: verified
// expect: native-ok
// mode: c23
// c-only: C's external linkage: C++'s gives the pointer an unknown value
// Pins: record 0078 item 11 (b) with record 0041 item 3: a C external-linkage pointer global with an initializer is known in `main`
// Pre-registered from record 0078 item 11 (Part P, draft 3 and the record's final text), before any run of the built code: verified in c23 only (C++'s external linkage gets an unknown value)
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
const int *xp = K;

int main(void)
{
  int a = xp[1];
  CERASTES_CHECK(a == 2);
  return a - 2;
}
