// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14, Audit A1's S1: `memcpy(p, src, n)` through a pointer local `char* p = m[0];` into a row of `char m[2][4]`: the range from `p` ends at the row's end: four bytes fit the row; the cell read back (`m[0][3] == 4`)
// Pre-registered from record 0075 item 14 and Audit A1's S1 (session 8), before any run: verifies in both modes [reasoned from the auditor's probes fit.c and fit2b.c, which verified in C23 on frozen/a; no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void pointer_local_memcpy(void)
{
  char m[2][4];
  char src[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  char* p = m[0];
  memcpy(p, src, 4);
  CERASTES_CHECK(m[0][3] == 4);
}
