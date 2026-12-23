// expect: rejected cerastes-unsupported_expression @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_local.c
//
// Pins: 749: in a contract no conversion adds or drops the pointee's `const` (`K **` compared with `K *const *`)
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

static int differ(unop *t, unop const *u)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2) && cerastes_reads_range(u, 2))
    CERASTES_REQUIRES(t != u)  // <- here
    CERASTES_ENSURES(cerastes_reads_range(t, 2) && cerastes_reads_range(u, 2))
{
  return t[0] != NULL && u[0] != NULL;
}

int main(void)
{
  unop m[2] = {inc, dec};
  return differ(m, table);
}
