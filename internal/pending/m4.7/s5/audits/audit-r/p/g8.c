#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
void fire(unop *t) CERASTES_REQUIRES(cerastes_reads(t[1])) CERASTES_ENSURES(cerastes_reads(t[1]));
static int handler(int x)
{
  unop t[2] = {NULL, NULL};
  t[1] = handler;
  fire(t);
  return x;
}
int main(void) { return handler(1); }
