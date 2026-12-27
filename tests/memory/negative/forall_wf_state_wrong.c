// expect: error overflow @ L25
// expect: error permission @ L33
// mode: c23, c++20
// twin: tests/memory/ptr_spec_wf_ties.c
// Pins: 0061 item 7, 0082 item 11: the rows of an `ensures` in the well-formedness method read the post-state ghost; with the pre-state ghost the `requires` would prove them: one `overflow` at `wide`'s ensures, one `permission` at `guarded`'s (`b[i]` is read where `a[0] > 0` and no atom holds `b[i]`)
#include <cerastes.h>

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

CERASTES_PURE bool succ_ok(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] + 1 <= 100;
}

CERASTES_PURE bool zero_if_head_positive(int i, const int *a, const int *b, int n)
{
  return !(0 <= i && i < n) || !(a[0] > 0) || b[i] == 0;
}

void wide(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && 1 <= n && n <= 100 && cerastes_forall(lt100, a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_forall(succ_ok, a, n))  // <- here
{
  (void)a;
  (void)n;
}

void guarded(int *a, const int *b, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && cerastes_reads_range(b, 1) && 2 <= n && n <= 100 && a[0] <= 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n) && cerastes_reads_range(b, 1) && cerastes_forall(zero_if_head_positive, a, b, n))  // <- here
{
  (void)a;
  (void)b;
  (void)n;
}
