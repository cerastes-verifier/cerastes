// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/forall_struct_loop_sites.c
// Pins: 0082 item 4 (F1b, listed false alarm, pinned; question 1981); M8: `p` has a range and is then assigned the address of a member `t` of a local structure: an assigned parameter's range is no place of the loop and a structure local frames no member read, so the invariant over `p[k].x` asks a `permission` that the program has (it is correct: a `check` in place of the loop verifies, and so does the loop with `p` assigned another range parameter)
// Pre-registered from record 0082 item 4 and question 1981, before any run of this file: the one error
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct O {
  struct P t;
  int z;
};

CERASTES_PURE bool x_is_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

void moved(struct P *p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  struct O o = {{0, 0}, 0};
  p = &o.t;  (void)(p == NULL);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && cerastes_forall(x_is_zero, p, i))  // <- here
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i = i + 1;
  }
}
