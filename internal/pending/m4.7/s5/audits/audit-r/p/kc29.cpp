#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
typedef int any_fn(int x);
static int one(int x) { (void)x; return 1; }
static int zero(int x) { (void)x; return 0; }
static pos_fn *t1[1] = {one};
static any_fn *t2[1] = {zero};
static auto pick(int k) -> decltype(t1[0]) { return k > 0 ? t1[0] : t2[0]; }
int main(void)
{
  return 0;
}
