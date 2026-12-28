// expect: error permission @ L22
// expect: error permission @ L27
// mode: c23, c++20
// twin: tests/memory/forall_member_contract.c
// Pins: 0061 item 7, 0082 items 4 and 6: the framing row in f__wf of a read that names no bound variable, a[5] of an array of four, over a member array of a parameter and of a global (the mutation lane of session 4 found no killer in the files it ran)
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

struct table gt;

CERASTES_PURE bool le_sixth(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] <= a[5];
}

void formal(const struct table *t)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(le_sixth, t->val, 4)) // <- permission
{
}

void global(void)
    CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_forall(le_sixth, gt.val, 4)) // <- permission
{
}
