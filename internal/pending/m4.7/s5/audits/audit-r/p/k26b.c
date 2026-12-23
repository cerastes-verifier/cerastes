#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
struct h { pos_fn **pp; };
static any_fn *t2[2] = {zero, zero};
static struct h go = {t2};
int main(void)
{
  pos_fn **p = go.pp;
  int r = p[0](1);
  CERASTES_CHECK(r > 0);
  return r;
}
