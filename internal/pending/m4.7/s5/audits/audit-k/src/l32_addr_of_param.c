// probe l32_addr_of_param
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
static int f(unop const *p) CERASTES_REQUIRES(cerastes_reads_range(p, 2)) CERASTES_ENSURES(cerastes_reads_range(p, 2)) { unop const **pp = &p; return pp != NULL; }
int main(void) { return f(table); }
