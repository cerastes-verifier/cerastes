// expect: rejected cerastes-forall_argument_mismatch @ L32
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
//
// Pins: 749: a quantifier whose function takes `K **` given a `K *const *`: the argument may add a pointee's `const`, never drop it
// Written from record 0076 item 10's last point (question 749) after its code, to pin forms that no test held (Audit K, S2)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const table[2] = {inc, dec};

CERASTES_PURE bool all_set(int i, unop *t, int n)
{
  return !(0 <= i && i < n) || t[i] != NULL;
}

static int first(unop const *t, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2))
    CERASTES_REQUIRES(cerastes_forall(all_set, t, 2))  // <- here
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0](x);
}

int main(void)
{
  return first(table, 1);
}
