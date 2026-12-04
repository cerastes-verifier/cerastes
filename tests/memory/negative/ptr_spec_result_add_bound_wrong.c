// expect: error out-of-bounds @ L13
// expect: error out-of-bounds @ L17
// expect: error out-of-bounds @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_spec_result_add.c
// Pins: 0065 item 7: the obligation of p + i in an ensures (the twin of at_bounded in the positive, with i <= n dropped): the requires gives 0 <= i but not i <= n, so forming p + i may go past the one-past-the-end address of the range; the row of f__wf (the contract's well-formedness, read once the function is called) fails at the ensures clause. A bodiless declaration, so the body's own rows do not add a second error. The second function is the twin of the positive's step_back: `p + -1` with no statement that p has room below it (p is only live): the bound row `0 <= offset_of(p) - 1` fails at its clause, a constant negative offset in the value form is not rejected. The third function is the twin of the positive's `neighbor` (the lifted pin range_reject_address_in_contract.c's `&p[1] != p` in a requires): with `n > 1` dropped the address `&p[1]` may pass the range's one-past-the-end address and its bound row fails at the requires clause
// REPAIRED under question 160 after edg-backend report 4 (c): the third function's ensures now gives the range back (it took the range in its requires and returned nothing, so the caller `use_neighbor` lost the permission and a `lifetime` error printed at L40 that is the program's own flaw): only the three out-of-bounds rows remain.
// Pre-registered from record 0065 item 7 (Part C), before any run: out-of-bounds at each ensures clause. UNSURE: the category (out-of-bounds by 0065 item 2's arithmetic message, or permission), the line (the clause, by 0037 item 7's rule for a contract), whether the caller's call line draws an error of its own, and whether the second function's row is the same category
#include <cerastes.h>

int *at_unbounded(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p + i);  // <- here

int *back_unroomed(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == p + -1);  // <- here

int neighbor_unbounded(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && &p[1] != p)  // <- here
    CERASTES_ENSURES(r, cerastes_owns_range(p, n));

void use_at(void)
{
  int a[3] = {1, 2, 3};
  int *e = at_unbounded(a, 3, 1);
  (void)e;
}

void use_back(void)
{
  int a[3] = {1, 2, 3};
  int *f = back_unroomed(a);
  (void)f;
}

void use_neighbor(void)
{
  int a[3] = {1, 2, 3};
  int n = neighbor_unbounded(a, 3);
  (void)n;
}
