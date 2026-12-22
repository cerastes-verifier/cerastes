// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 16, 17 and 19 (H1 audit issue 2; once the workaround of the limit that heap_array_loop_struct_member_ptr_unit.c pinned and S11 Part A lifted: that file now verifies too): a loop that writes through a pointer `r` into a heap structure's `int` member (`r = &s->b`) AND names the structure pointer `s` (`s->a = i`), beside an n-slot `int` block filled by `p[i]`: verifies (audit probe d16: the structure pointer named in the loop keeps the structure's places)
// Pre-registered from audit H1 (build/m4.5e2/s5/auditor-report-H1.md), before any run; probe d16_struct_member_vacuity.c without its false check (the audit: only that check was reported); UNSURE: none beyond the probe
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct pair { int a; int b; };
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int *r = NULL;
  struct pair *s = (struct pair *)malloc(sizeof(struct pair));
  if (s == NULL) {
    free(p);
    return -1;
  }
  s->a = 1;
  s->b = 1;
  r = &s->b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *r = 9;
    s->a = i;
    p[i] = 1;
    i++;
  }
  free(s);
  free(p);
  return 0;
}
