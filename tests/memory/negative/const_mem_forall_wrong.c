// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_forall.c
// Pins: an element of the mutable array of a local with a `const` member breaks the quantified clause
// Pre-registered at the join of S15's Part M with M4.5e3's session 4, before any run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int id;
  int m[4];
};

CERASTES_PURE bool pos_at(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] > 0; }
int of_local(void)
{
  struct rec s = {7, {1, 2, 3, 4}};
  s.m[2] = 0;
  CERASTES_CHECK(cerastes_forall(pos_at, s.m, 4));  // <- here
  return s.id;
}
