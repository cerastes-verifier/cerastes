#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct tab { int n; unop f[2]; };
void fire(const struct tab *s) CERASTES_REQUIRES(cerastes_reads(s->f[1])) CERASTES_ENSURES(cerastes_reads(s->f[1]));
static int handler(int x)
{
  struct tab o = {0, {NULL, NULL}};
  o.f[1] = handler;
  fire(&o);
  return x;
}
int main(void) { return handler(1); }
