// expect: rejected cerastes-verifier_header_name @ L16
// mode: c23, c++20
// twin: tests/vlibc/vlibc_alloc_roundtrip.c
// Pins: record 0083 item 10 (questions 2127, 2145, 2151): `vlibc_free` behind a bare `<stdlib.h>` is a name only cerastes sees (no compiler declares it there), so the call is refused.
// Pre-registered from question 2151 (the owner's (a)), record 0083 item 10 and record 0011's amendment of 2026-12-28, before edg-backend-B's rules stood.
#include <stdlib.h>
#include <cerastes.h>

int f(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 2;
  vlibc_free(p);  // <- here
  return 0;
}
