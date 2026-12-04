// expect: error precondition @ L29
// mode: c23, c++20
// twin: tests/memory/ptr_spec_second_pointer_value.c
// Pins: record 0067 item 10: closes the S55 survivor group "amount-raised of the `reads_range` value-permission row at an offset with a variable amount" (ptr_spec_second_pointer_value_wrong.c's row 154): the caller holds only a read fraction of its five elements, which the callee's row accepts, and does not know that the elements are below 100, so ONLY the callee's `forall` fails (precondition at the call); a row that asked for write permission would add a permission error
// Pre-registered from record 0067 item 10, before any run: one `precondition` at the call in both modes
#include <cerastes.h>

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

int tail_same(const int *p, const int *q, int n, int k)
    CERASTES_REQUIRES(cerastes_reads_range(p + k, n) && q == p + k && 0 <= k && k <= 100 && 1 <= n && n <= 100 && cerastes_forall(lt100, q, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p + k, n) && cerastes_forall(lt100, q, n))
{
  (void)p;
  (void)q;
  (void)n;
  (void)k;
  return 0;
}

int caller(const int *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 5))
    CERASTES_ENSURES(r, cerastes_reads_range(p, 5))
{
  int k = 1;
  return tail_same(p, p + k, 4, k);  // <- here
}
