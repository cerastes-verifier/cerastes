// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10, audit round C-a's finding 1 (built by the lowering's C4): a `pure` application whose callee does NOT read through its pointer argument (`pick` ignores it), given `p + 1` and `&p[1]` over a pointer parameter (in a `requires`, with its caller, and in a `check`), `a + 1` and `&a[1]` over a local array and `g + 1` over a global array (in a `check` of `main`), and `a + 1` and `g + 1` in a loop invariant; the encoder built the node and the lowering reached its internal error (exit 3) before C4. The replacement of ptr_arith_reject_pure_arg.c's `pick(p + 1, 0)` over the three positions the audit named
// Pre-registered from audit round C-a (finding 1), before any run: verifies. UNSURE: every function (the whole file is unprobed in this shape; `pick(&p[1], 0)` in a requires, `g + 1` in an invariant of `main`, and the caller `use_requires` passing `a` as `p` are the likeliest to differ); one failure fails the whole positive (split it on the orchestrator's word). Corrected after the fifth end-to-end probe (question 160, a program fault, no row changed): `use_requires` returned `x + y + a[0] - 1`, and `a[0]` is unconstrained after the two calls (their ensures give back the range with no value), so the subtraction may overflow: a correct error of the test's own program; it now returns `x + y` (both are 0 by the callees' ensures)
#include <cerastes.h>

CERASTES_PURE int pick(const int *, int i)
{
  return i;
}

static int g[4] = {1, 2, 3, 4};

int in_requires(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && pick(p + 1, 0) == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3) && r == 0)
{
  (void)p;
  return 0;
}

int in_requires_addr(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && pick(&p[1], 0) == 0)
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3) && r == 0)
{
  (void)p;
  return 0;
}

int in_check(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  CERASTES_CHECK(pick(p + 1, 0) == 0);
  CERASTES_CHECK(pick(&p[1], 0) == 0);
  (void)p;
  return 0;
}

int use_requires(void)
{
  int a[3] = {1, 2, 3};
  int x = in_requires(a);
  int y = in_requires_addr(a);
  return x + y;
}

int main(void)
{
  int a[3] = {1, 2, 3};
  int i = 0;
  CERASTES_CHECK(pick(a + 1, 0) == 0);
  CERASTES_CHECK(pick(&a[1], 0) == 0);
  CERASTES_CHECK(pick(g + 1, 0) == 0);
  CERASTES_INVARIANT(0 <= i && i <= 2 && pick(a + 1, 0) == 0 && pick(g + 1, 0) == 0)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    i += 1;
  }
  return a[0] - g[0];
}
