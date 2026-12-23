// probe l28e_elem_cell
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
static void set(unop *c) CERASTES_REQUIRES(cerastes_owns(*c)) CERASTES_ENSURES(cerastes_owns(*c)) { *c = dec; }
int main(void) { set(&table[0]); return 0; }
