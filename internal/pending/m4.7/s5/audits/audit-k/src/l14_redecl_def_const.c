// probe l14_redecl_def_const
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
static void w2(unop *t) CERASTES_REQUIRES(cerastes_owns_range(t, 2)) CERASTES_ENSURES(cerastes_owns_range(t, 2));
static void w2(unop const *t) CERASTES_REQUIRES(cerastes_owns_range(t, 2)) CERASTES_ENSURES(cerastes_owns_range(t, 2)) { (void)t; }
int main(void) { unop m[2] = {inc, dec}; w2(m); return 0; }
