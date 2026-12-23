#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int pos_fn(int x) CERASTES_ENSURES(r, r > 0);
static int zero(int x) { (void)x; return 0; }
struct tb { int n; pos_fn *t[2]; };
struct en { int k; pos_fn *cb; };
int main(void)
{
  pos_fn *t[2] = {NULL, NULL}; pos_fn **p = t; *(p + 1) = zero; p[0] = zero;
  return 0;
}
