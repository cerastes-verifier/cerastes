// expect: rejected cerastes-unsupported_annotation @ L11
// expect: rejected cerastes-unsupported_annotation @ L18
// expect: rejected cerastes-unsupported_annotation @ L25
// mode: c23, c++20
// twin: tests/memory/ptr_spec_elem_atom_get_set.c
// Pins: 0065 items 1 and 9: `live` of an element or of an offset pointer is rejected (M8): `live(p)` already says the object is live
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes e05, e06, e07 (gate open))
#include <cerastes.h>

int f1(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_live(p[1]))  // <- here
{
  (void)p;
  return 0;
}

int f2(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_live(p + 1))  // <- here
{
  (void)p;
  return 0;
}

int f3(int *p, int n)
    CERASTES_REQUIRES(n > 2 && cerastes_live(&p[1]))  // <- here
{
  (void)p;
  return 0;
}
