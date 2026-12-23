#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct ent { int k; unop cb; };
void fire(const struct ent *e) CERASTES_REQUIRES(cerastes_reads(e[1])) CERASTES_ENSURES(cerastes_reads(e[1]));
static int handler(int x)
{
  struct ent a[2] = {{1, NULL}, {2, NULL}};
  a[1].cb = handler;
  fire(a);
  return x;
}
int main(void) { return handler(1); }
