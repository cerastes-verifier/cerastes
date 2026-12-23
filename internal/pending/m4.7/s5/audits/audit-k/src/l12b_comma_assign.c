// probe l12b_comma_assign
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[2] = {inc, dec};
static void wr(unop *t)
    CERASTES_REQUIRES(cerastes_owns_range(t, 2))
    CERASTES_ENSURES(cerastes_owns_range(t, 2))
{
  t[0] = dec;
}
static int f(unop const *p, int c) CERASTES_REQUIRES(cerastes_reads_range(p, 2)) CERASTES_ENSURES(cerastes_reads_range(p, 2)) { unop m[2] = {inc, dec}; unop *q = m; q = (c, p); q[0] = dec; return 0; }
int main(void) { return f(table, 0); }
