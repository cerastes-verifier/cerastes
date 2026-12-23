// probe x3_impl_holds_table_local
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int self(int x);
static int dec(int x) { return x > INT_MIN ? x - 1 : x; }
static unop const table[2] = {self, dec};
static int self(int x)
{
  int i = x > 0 ? 1 : 0;
  return table[i] != NULL;
}
static int run(unop const *t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  if (t[i] != NULL) { return t[i](x); }
  return x;
}
int ext(unop const *t, int n)
    CERASTES_REQUIRES(cerastes_reads_range(t, n))
    CERASTES_ENSURES(cerastes_reads_range(t, n));
static int f(int x)
{
  unop const *p = table;
  int r = p[0] != NULL ? p[0](x) : 0;
  CERASTES_CHECK(p[1] == dec);
  CERASTES_CHECK(r == 4242); // WRONG
  return r;
}
int main(void) { return f(1); }
