// probe l14c_block_extern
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
int r3(unop *t) CERASTES_REQUIRES(cerastes_owns_range(t, 2)) CERASTES_ENSURES(cerastes_owns_range(t, 2)) { t[0] = dec; return 0; }
int main(void) { extern int r3(unop const *t); return r3(table); }
