// expect: error out-of-bounds @ L10
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_add.c
// Pins: 0065 item 7: the obligation of p + i in an ensures (the twin of at_bounded in the positive, with i <= n dropped): the requires gives 0 <= i but not i <= n, so forming p + i may go past the one-past-the-end address of the range; the row of f__wf (the contract's well-formedness, read once the function is called) fails at the ensures clause. A bodiless declaration, so the body's own rows do not add a second error
// Pre-registered from record 0065 item 7 (Part C), before any run: out-of-bounds at the ensures clause. UNSURE: the category (out-of-bounds by 0065 item 2's arithmetic message, or permission) and the line (the clause, by 0037 item 7's rule for a contract) and whether the caller's call line draws an error of its own
#include <cerastes.h>

int *at_unbounded(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i);  // <- here

void use(void)
{
  int a[3] = {1, 2, 3};
  int *e = at_unbounded(a, 3, 1);
  (void)e;
}
