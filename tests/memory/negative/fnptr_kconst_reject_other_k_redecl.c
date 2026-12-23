// expect: rejected cerastes-annotation_mismatch @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
//
// Pins: 749: K is compared through the `const` across declarations: the parameter is `pos_fn *const *` in one and `any_fn *const *` in the other
// Written from record 0076 item 10's last point (question 749) after its code, to pin forms that no test held (Audit K, S2)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int pos_fn(int x)
    CERASTES_REQUIRES(x > 0);
typedef int any_fn(int x);

static int need(int x)
    CERASTES_REQUIRES(x > 0)
{
  return x;
}

static pos_fn *const ptab[2] = {need, need};

static int first(pos_fn *const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2));

static int first(any_fn *const *t)  // <- here
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0] != NULL ? t[0](-1) : 0;
}

int main(void)
{
  return first(ptab);
}
