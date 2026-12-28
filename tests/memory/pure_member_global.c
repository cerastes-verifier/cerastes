// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 6 (F2): a global structure's array member gt.val as the argument of a pure function in a contract (the front end folds it to an address constant: built only if the constant's reader takes member steps to the whole array, else pinned at M8)
// Pre-registered from record 0082 item 6 (F2), before the code: verifies (or, if the constant is not read, refused)
#include <cerastes.h>
#include <stddef.h>

struct table {
  int len;
  int val[4];
};

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
{
  return a[0];
}

struct table gt;

int head_global(void)
    CERASTES_REQUIRES(cerastes_reads(gt) && first(gt.val, 4) >= 0)
    CERASTES_ENSURES(r, cerastes_reads(gt) && r == first(gt.val, 4) && r >= 0)
{
  return gt.val[0];
}
