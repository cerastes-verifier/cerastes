#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
// a correct program (b03c without the false check): expected to verify; b03c had no verdict in 300 s
struct buf { int* data CERASTES_OWNING; int n; };
void fire(void) CERASTES_ENSURES(true);
int next(void)
{
  CERASTES_OWNING static int* cache = NULL;
  fire();
  return cache != NULL;
}
int next2(void)
{
  static struct buf s;
  fire();
  return s.n < 0;
}
int both(void) { next(); next2(); fire(); return 0; }
