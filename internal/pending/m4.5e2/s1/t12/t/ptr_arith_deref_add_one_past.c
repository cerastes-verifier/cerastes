// expect: error out-of-bounds @ L14
// expect: error permission @ L14
// expect: error unsequenced @ L22
// mode: c23, c++20
// twin: tests/memory/ptr_arith_deref_forms.c
// Pins: 0065 item 3: *(p + n) under owns_range(p, n) is p[n]: out-of-bounds at the access (the bound row of record 0059 item 4, ahead of the permission row, which fails as well at the same line: as for p[n] in range_index_bound_high.c; the first run, question 160); and *(q - 1) read beside a write of the same element, a[0], in one expression (record 0039 item 3: the operands are unsequenced and the cells may be one: unsequenced at the return; the Sequencer keys *q by the variable q and a[0] by the array, so only the path-precise row sees that they meet)
// Pre-registered from record 0065 item 3, before any run
#include <cerastes.h>

int past(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return *(p + n);  // <- here
}

int same_element(void)
    CERASTES_ENSURES(r, r == 6)
{
  int a[3] = {1, 2, 3};
  int *q = a + 1;
  return *(q - 1) + (a[0] = 5);  // <- here
}
