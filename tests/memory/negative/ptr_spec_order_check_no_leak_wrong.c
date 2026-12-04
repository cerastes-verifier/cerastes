// expect: error pointer-comparison @ L16
// expect: error pointer-comparison @ L29
// mode: c23, c++20
// twin: tests/memory/ptr_spec_order_statement.c
// Pins: 0065 item 7 (audit round C-a asks for a LEAK test: an ordering statement in a `check` must not leak into the code's comparisons). `leak_negated`: two local arrays, `check(!(p < q))` is TRUE over two arrays and must give no one-object fact, so the code comparison `if (p < q)` that follows still reports `pointer-comparison` (its one-object row), as if the check had not been written. `leak_true`: one array a and one array b, `check(p <= p + 1)` (p = a) is true (and puts `p` and `p + 1` in one object, which says nothing about q = b), then `if (p < q)`: one `pointer-comparison` at the `if`. In both functions the annotation HOLDS, so the only error is the code comparison's (a failed check would end Silicon's path at the check and hide the row after it: the earlier draft's `leak`, with `check(p <= q)` false, is removed for that reason)
// Pre-registered from record 0065 item 7 (Part C, audit round C-a), before any run, and corrected under question 160 after edg-backend report 4 and the audit (the L17 row of the earlier draft cannot print): one pointer-comparison at each `if`. UNSURE: whether `check(p <= p + 1)` draws an error of its own (its bound row: p + 1 is inside a's two elements, so none expected) and whether a lifetime row of a check's value form fires (audit finding 12)
#include <cerastes.h>

int leak_true(void)
{
  int a[2] = {0, 0};
  int b[2] = {0, 0};
  int *p = a;
  int *q = b;
  CERASTES_CHECK(p <= p + 1);
  if (p < q) {  // <- here
    return 1;
  }
  return a[0] + b[0];
}

int leak_negated(void)
{
  int a[2] = {0, 0};
  int b[2] = {0, 0};
  int *p = a;
  int *q = b;
  CERASTES_CHECK(!(p < q));
  if (p < q) {  // <- here
    return 1;
  }
  return a[0] + b[0];
}
