#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
void fire(unop t[2]) CERASTES_REQUIRES(cerastes_reads_range(t, 2)) CERASTES_ENSURES(cerastes_reads_range(t, 2));
static int handler(int x)
{
  unop t[2] = {handler, NULL};
  fire(t);
  return x;
}
int main(void) { return handler(1); }
