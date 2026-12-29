// expect: error overflow @ L29
// expect: error overflow @ L34
// expect: error overflow @ L39
// expect: error overflow @ L44
// mode: c23, c++20
// twin: tests/memory/forall_member_contract.c
// Pins: 0061 item 7, 0082 items 4 and 6: the overflow rows of f__wf for a quantified subtraction and a quantified division over a member array, of a parameter and of a global (no must-fail test expects this over a member array)
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

struct table gt;

CERASTES_PURE bool above(int i, const int *a, int n, int d)
{
  return !(0 <= i && i < n) || a[i] - d >= 0;
}

CERASTES_PURE bool quot(int i, const int *a, int n, int d)
{
  return !(0 <= i && i < n) || a[i] / d >= 0;
}

void sub_formal(const struct table *t, int d)
    CERASTES_REQUIRES(cerastes_reads(*t) && cerastes_forall(above, t->val, 4, d)) // <- overflow
{
}

void sub_global(int d)
    CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_forall(above, gt.val, 4, d)) // <- overflow
{
}

void div_formal(const struct table *t, int d)
    CERASTES_REQUIRES(cerastes_reads(*t) && d != 0 && cerastes_forall(quot, t->val, 4, d)) // <- overflow
{
}

void div_global(int d)
    CERASTES_REQUIRES(cerastes_reads(gt) && d != 0 && cerastes_forall(quot, gt.val, 4, d)) // <- overflow
{
}
