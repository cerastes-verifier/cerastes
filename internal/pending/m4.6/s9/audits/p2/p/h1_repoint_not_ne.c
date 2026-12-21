#include <cerastes.h>
#include <stddef.h>
struct leaf { char *x; };
struct mid { struct leaf *b; };
struct leaf gl;
void swap_in(struct mid *a, struct leaf *n)
    CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*a->b) && cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*n) && a->b == n && n->x == cerastes_old(n->x)
                     && !(a->b->x != cerastes_old(a->b->x)));

int f(void)
    CERASTES_REQUIRES(cerastes_owns(gl))
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  struct leaf l2 = { &y[0] };
  struct mid m = { &gl };
  gl.x = &x[1];
  swap_in(&m, &l2);
  return 1;
}
