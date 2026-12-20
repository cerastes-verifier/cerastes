// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14, Audit A1's S1: `memset(v[1].a, 0, n)` into the member array `char a[3]` of the element `v[1]` of an array of structs (an `int` precedes it): the range ends at the member's end: three bytes fit `a`; the cell read back (`v[1].a[2] == 0`)
// Pre-registered from record 0075 item 14 and Audit A1's S1 (session 8), before any run: verifies in both modes [reasoned from the auditor's probes fit.c and fit2b.c, which verified in C23 on frozen/a; no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

struct P
{
  int n;
  char a[3];
};

void element_memset(void)
{
  struct P v[2] = {{0, {1, 1, 1}}, {0, {1, 1, 1}}};
  memset(v[1].a, 0, 3);
  CERASTES_CHECK(v[1].a[2] == 0);
}
