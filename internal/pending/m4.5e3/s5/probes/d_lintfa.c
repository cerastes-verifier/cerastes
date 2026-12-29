// expect: verified
// mode: c23
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

struct table gt;

CERASTES_PURE bool ge_first(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= a[0];
}

void global(void)
    CERASTES_REQUIRES(cerastes_reads(gt) && cerastes_forall(ge_first, gt.val, 4))
{
}
