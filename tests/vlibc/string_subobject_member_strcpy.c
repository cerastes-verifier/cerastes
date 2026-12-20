// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14, Audit A1's S1: `strcpy(s.a, ...)` into the member array `char a[4]` that the member `b` follows: the range ends at the member's end: a three-character source fits `a`; the bytes read back (`s.a[2] == 'c'`)
// Pre-registered from record 0075 item 14 and Audit A1's S1 (session 8), before any run: verifies in both modes [reasoned from the auditor's probes fit.c and fit2b.c, which verified in C23 on frozen/a; no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

struct S
{
  char a[4];
  char b[4];
};

void member_strcpy(void)
{
  struct S s;
  strcpy(s.a, "abc");
  CERASTES_CHECK(s.a[2] == 'c');
}
