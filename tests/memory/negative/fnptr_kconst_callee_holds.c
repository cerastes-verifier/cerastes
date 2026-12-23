// expect: error permission @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_pass_table.c
// Pins: 749 advisor (g): a callee that reads the table by name (at a parameter index: C folds `table[0] != NULL` to a constant) and receives it
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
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

static int both(unop const *t, int i)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2) && 0 <= i && i < 2)
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return table[i] != NULL && t[0] != NULL;
}

int main(void)
{
  return both(table, 0);  // <- here
}
