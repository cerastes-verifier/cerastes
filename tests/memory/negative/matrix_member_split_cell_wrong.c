// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/matrix_member_split.c
// Pins: 0064 items 4 and 12 (audit round S5, finding 5; the auditor's sf_f01d_bad): the C-level failing twin of the positive's local_cells, where the unknown pointer beside a structure is a matrix cell: pick2 returns a (here &u.m[1][1]) when c is nonzero, so after *q = 9 the cell u.m[1][1] is 9, not 4, and the check fails (the lowering's _local_pick_matrix_cell_wrong_fail was the only twin until this file)
// Pre-registered from record 0064 items 4 and 12 and the auditor's S5 finding 5 (it failed `check` in both modes on the build it audited), before any run: the one error
#include <cerastes.h>

struct U2 {
  int m[2][2];
  int c;
};

int *pick2(int *a, int *b, int c)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b))
    CERASTES_ENSURES(r, cerastes_owns(*a) && cerastes_owns(*b) && r == (c != 0 ? a : b));

int local_cells_wrong(int c)
{
  struct U2 u = {{{1, 2}, {3, 4}}, 5};
  int x = 0;
  int *q = pick2(&u.m[1][1], &x, c);
  *q = 9;
  CERASTES_CHECK(u.m[1][1] == 4);  // <- here
  return u.c;
}
