// expect: error permission @ L37
// expect: error permission @ L49
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_global_held.c
// Pins: 0082 item 4 (F1b), Audit B should-fix 1: a quantified invariant over a global array of structures that the function holds nothing of reports `permission` at the invariant and nothing else (no `invariant.not.established` or `not.wellformed` for the reason insufficient.permission, exit status 1), with and without a guard that reads a member
// Pre-registered from record 0082 item 4 (F1b) and the Audit B probes auditor-b/p/z5_global_arr_noatom.c and z8_global_arr_noatom_guard.c
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct I {
  bool used;
  int v;
};

CERASTES_PURE bool x_small(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x <= 2147483647;
}

CERASTES_PURE bool used_small(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || !p[k].used || p[k].v <= 2147483647;
}

struct P ga[2];
struct I gu[2];

int fact(void)
    CERASTES_ENSURES(r, r == 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(x_small, ga, 2))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return 0;
}

int guarded(void)
    CERASTES_ENSURES(r, r == 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && cerastes_forall(used_small, gu, 2))  // <- here
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i = i + 1;
  }
  return 0;
}
