// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3 (S15, question 1522); was `negative/fnptr_kconst_reject_contract_mixed.c`: a contract compares a `K **` with a `K *const *`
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
  return differ(m, table);
}
