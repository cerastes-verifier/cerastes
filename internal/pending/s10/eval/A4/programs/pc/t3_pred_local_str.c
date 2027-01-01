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
  struct txt *t = (struct txt *)malloc(sizeof(struct txt));
  if (t == NULL) {
    return 0;
  }
  t->n = 0;
  CERASTES_FOLD(txtp(t));
  char b[4] = "abc";
  b[3] = 100;
  size_t n = strlen(b);
  CERASTES_UNFOLD(txtp(t));
  free(t);
  return n == 4 ? 0 : 1;
}
