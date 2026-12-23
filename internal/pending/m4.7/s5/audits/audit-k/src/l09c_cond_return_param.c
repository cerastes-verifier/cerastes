// probe l09c_cond_return_param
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
static unop *g(int c, unop *m, unop const *p) CERASTES_REQUIRES(cerastes_owns_range(m, 2) && cerastes_reads_range(p, 2)) CERASTES_ENSURES(cerastes_owns_range(m, 2) && cerastes_reads_range(p, 2)) { return c ? m : p; }
int main(void) { unop m[2] = {inc, dec}; unop *q = g(0, m, table); return q != NULL; }
