// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663): the chain exception: `p <= r && r < p + n` relates two pointers of one array (same-root inputs `p` and `p + n`, one parameter with element offsets): accepted although two designations of the result are joined by `&&`; the caller checks `a <= l && l < a + 3`
// Pre-registered from decision 0037 item 12 as amended in M4.6 session 9 (question 663, the second build: orderings, same-root, frame tie, chain exception), before any run on the new binary: verifies in both modes (the bodiless form of ptr_spec_struct_values.c `last` and ptr_spec_result_order.c)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

int *last(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && p <= r && r < p + n);

int use(void)
{
  int a[3] = {1, 2, 3};
  int *l = last(a, 3);
  CERASTES_CHECK(a <= l && l < a + 3);
  (void)l;
  return a[0];
}
