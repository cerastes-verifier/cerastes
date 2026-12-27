// expect: error precondition @ L34
// mode: c23, c++20
// twin: tests/memory/const_conv_fnptr_contract_mixed.c
// Pins: the comparison across `const` is checked: one table passed for both does not satisfy `t != u`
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
    CERASTES_REQUIRES(t != u)
    CERASTES_ENSURES(cerastes_reads_range(t, 2) && cerastes_reads_range(u, 2))
{
  return t[0] != NULL && u[0] != NULL;
}

int main(void)
{
  unop m[2] = {inc, dec};
  return differ(m, table) + differ(m, m);  // <- here
}
