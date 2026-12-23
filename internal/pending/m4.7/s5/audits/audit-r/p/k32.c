#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static any_fn *const ct2[1] = {zero};
int main(void)
{
  pos_fn *t1[1] = {one};
  pos_fn *p = t1[0] == NULL ? NULL : ct2[0];
  int r = p(1);
  CERASTES_CHECK(r > 0);
  return r;
}
