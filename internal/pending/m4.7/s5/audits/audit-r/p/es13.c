#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
static int zero(int x) { (void)x; return 0; }
struct tb { int n; pos_fn *t[2]; };
struct en { int k; pos_fn *cb; };
int main(void)
{
  struct tb o = {0, {NULL, zero}};
  return 0;
}
