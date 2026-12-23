#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct tab { unop f[2]; };
struct outer { int n; struct tab in; };
void fire(const struct outer *s) CERASTES_REQUIRES(cerastes_reads(s->in)) CERASTES_ENSURES(cerastes_reads(s->in));
static int handler(int x)
{
  struct outer o = {0, {{NULL, NULL}}};
  o.in.f[1] = handler;
  fire(&o);
  return x;
}
int main(void) { return handler(1); }
