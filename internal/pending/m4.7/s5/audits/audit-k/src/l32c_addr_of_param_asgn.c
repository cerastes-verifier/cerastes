// probe l32c_addr_of_param_asgn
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
static int f(unop const *p, unop *m) CERASTES_REQUIRES(cerastes_reads_range(p, 2) && cerastes_owns_range(m, 2)) CERASTES_ENSURES(cerastes_reads_range(p, 2) && cerastes_owns_range(m, 2)) { *&m = p; m[0] = dec; return 0; }
int main(void) { unop m[2] = {inc, dec}; return f(table, m); }
