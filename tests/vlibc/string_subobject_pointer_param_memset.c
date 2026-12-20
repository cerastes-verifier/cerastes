// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14, Audit A1's S1: `memset(s->a, 'x', n)` through an owned pointer parameter (`owns(*s)`) into the member array `char a[4]` of `*s`: the range ends at the member's end: four bytes fit `a`; the cell read back (`s->a[3] == 'x'`) and the ownership returned
// Pre-registered from record 0075 item 14 and Audit A1's S1 (session 8), before any run: verifies in both modes [reasoned from the auditor's probes fit.c and fit2b.c, which verified in C23 on frozen/a; no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

struct S
{
  char a[4];
  char b[4];
};

void pointer_param_memset(struct S* s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  memset(s->a, 'x', 4);
  CERASTES_CHECK(s->a[3] == 'x');
}
