// expect: error precondition @ L30
// expect: error check @ L36
// mode: c23, c++20
// twin: tests/memory/ptr_spec_argument_constant_first.c
// Pins: 0065 item 10 (as built, question 539): the twin of ptr_spec_argument_constant_first.c, so that the `1 + p` spelling is a node that is CHECKED and not one that is dropped: a caller whose cell at the shifted interval is negative fails the callee's `forall(nonneg, 1 + p, n - 1)` (a precondition at the call), and `first(1 + a, 3) == 3` over `{-1, 2, 3, 4}` fails as a check, the callee's value being 2
// Pre-registered from record 0065 item 10 "As built" before any run: one `precondition` at the call of `second` (L30), one `check` at L36; both modes. Repaired after question 543 (the check's application of a quantified callee at `1 + a` is rejected; it is now `first`, a callee without a quantified clause, and the pin file has the rejected spelling): rows moved by one line, comment text and program only
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[0];
}

int second(const int *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(nonneg, 1 + p, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  return p[1];
}

int use_second(void)
{
  int a[3] = {5, -2, 3};
  return second(a, 3);  // <- here
}

int in_check(void)
{
  int a[4] = {-1, 2, 3, 4};
  CERASTES_CHECK(first(1 + a, 3) == 3);  // <- here
  return a[0];
}
