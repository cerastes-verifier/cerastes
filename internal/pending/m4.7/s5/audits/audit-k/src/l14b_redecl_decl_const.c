// probe l14b_redecl_decl_const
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
static int r2(unop const *t) CERASTES_REQUIRES(cerastes_reads_range(t, 2)) CERASTES_ENSURES(cerastes_reads_range(t, 2));
static int r2(unop *t) CERASTES_REQUIRES(cerastes_reads_range(t, 2)) CERASTES_ENSURES(cerastes_reads_range(t, 2)) { return t[0] != NULL; }
int main(void) { return r2(table); }
