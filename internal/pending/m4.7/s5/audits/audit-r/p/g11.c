#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct ent { int k; unop cb; };
void fire(const struct ent *e, int n) CERASTES_REQUIRES(n == 2 && cerastes_reads_range(&e->k, 1)) CERASTES_ENSURES(true);
static int handler(int x)
{
  struct ent a[2] = {{1, NULL}, {2, NULL}};
  a[1].cb = handler;
  fire(a, 2);
  return x;
}
int main(void) { return handler(1); }
