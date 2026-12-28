// expect: error precondition @ L36
// expect: error postcondition @ L43
// expect: error permission @ L47
// mode: c23, c++20
// twin: tests/memory/pure_member_global.c
// Pins: 0082 item 6 (F2) twin for a global structure's array member as an application's argument (the folded address constant): `negative_head` calls with gt.val[0] == -1, `wrong_element` returns gt.val[1] where the ensures names first(gt.val, 4), `no_atom` applies first to gt.val without owns(gt) or reads(gt)
// Pre-registered from record 0082 item 6 (F2), before the code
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
    CERASTES_ENSURES(r, cerastes_reads(gt) && r >= 0)
{
  return gt.val[0];
}

int negative_head(void)
    CERASTES_REQUIRES(cerastes_owns(gt))
    CERASTES_ENSURES(r, cerastes_owns(gt))
{
  gt.val[0] = -1;
  return head_global(); // <- pre
}

int wrong_element(void)
    CERASTES_REQUIRES(cerastes_reads(gt))
    CERASTES_ENSURES(r, cerastes_reads(gt) && r == first(gt.val, 4))
{
  return gt.val[1]; // <- post
}

void no_atom(void)
    CERASTES_REQUIRES(first(gt.val, 4) >= 0) // <- noatom
{
}
