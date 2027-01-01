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

struct vec *mkvec(int n)
    CERASTES_REQUIRES(0 <= n && n <= 4)
    CERASTES_ENSURES(r, vecp(r))
{
  struct vec *v = (struct vec *)malloc(sizeof(struct vec));
  if (v == NULL) {
    abort();
  }
  v->a[0] = 0;
  v->a[1] = 0;
  v->a[2] = 0;
  v->a[3] = 0;
  v->n = n;
  CERASTES_FOLD(vecp(v));
  return v;
}
void push(struct vec *v, int x)
    CERASTES_REQUIRES(vecp(v))
    CERASTES_ENSURES(vecp(v))
{
  CERASTES_UNFOLD(vecp(v));
  v->a[v->n] = x;
  if (v->n < 4) {
    v->n = v->n + 1;
  }
  CERASTES_FOLD(vecp(v));
}
int main(void)
{
  struct vec *v = mkvec(4);
  push(v, 1);
  CERASTES_UNFOLD(vecp(v));
  free(v);
  return 0;
}
