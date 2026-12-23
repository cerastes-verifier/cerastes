#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
static int zero(int x) { (void)x; return 0; }
static int zero2(int x) { (void)x; return 0; }
static pos_fn *pick(int k) CERASTES_ENSURES(r, r != NULL)
{
  (void)k;
  struct { pos_fn *cb; } s = {zero}; return s.cb;
}
int main(void)
{
  int r = pick(1)(1);
  CERASTES_CHECK(r > 0); // wrong: zero gives 0
  return r;
}
