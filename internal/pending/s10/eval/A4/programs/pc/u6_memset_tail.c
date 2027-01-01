#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct vec { int a[4]; int n; };
struct txt { char text[8]; int n; };

CERASTES_PREDICATE bool vecp(struct vec *v)
{
  return cerastes_owns_block(v) && 0 <= v->n && v->n <= 4;
}

CERASTES_PREDICATE bool txtp(struct txt *t)
{
  return cerastes_owns_block(t);
}

int main(void)
{
  char b[8];
  memset(b, 0, 4);
  return b[5] == 0 ? 0 : 1;
}
