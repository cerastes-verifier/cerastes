// probe y2_mutable_local_lent
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop gm[2] = {inc, dec};
static void clobber(void) { gm[0] = NULL; }
static int rdc(unop const *t, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2) && t[0] != NULL)
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  return t[0](x);
}
static int f(int x)
{
  unop m[2] = {inc, dec};
  unop const *p = m;
  int r = rdc(p, x);
  m[1] = NULL;
  CERASTES_CHECK(p[1] == dec); // WRONG
  return r;
}
int main(void) { return f(1); }
