#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
struct tab { unop m[2][2]; };
void fire(const struct tab *s) CERASTES_REQUIRES(cerastes_reads(*s)) CERASTES_ENSURES(cerastes_reads(*s));
static int handler(int x)
{
  struct tab o = {{{NULL, NULL}, {NULL, NULL}}};
  o.m[1][1] = handler;
  fire(&o);
  return x;
}
int main(void) { return handler(1); }
