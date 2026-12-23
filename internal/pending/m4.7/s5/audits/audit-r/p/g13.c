#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct tab { unop f[2]; };
void fire(const struct tab *s) CERASTES_REQUIRES(s == NULL || cerastes_reads(*s)) CERASTES_ENSURES(s == NULL || cerastes_reads(*s));
static int handler(int x)
{
  struct tab o = {{NULL, NULL}};
  o.f[1] = handler;
  fire(&o);
  return x;
}
int main(void) { return handler(1); }
