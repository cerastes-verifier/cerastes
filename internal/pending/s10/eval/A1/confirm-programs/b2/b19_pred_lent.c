#include <cerastes.h>
#include <stdlib.h>
struct node { int v; };
CERASTES_PREDICATE bool cell(struct node *p)
{
  return cerastes_owns_block(p);
}
int kill(struct node *p)
    CERASTES_REQUIRES(cell(p))
    CERASTES_ENSURES(r, r == 7)
{
  CERASTES_UNFOLD(cell(p));
  free(p);
  return 7;
}
int main(void)
{
  int a[2] = {0, 0};
  struct node *p = (struct node *)malloc(sizeof(struct node));
  if (p == NULL) {
    return 0;
  }
  p->v = 1;
  CERASTES_FOLD(cell(p));
  struct node *q = NULL;
  a[(q = p) != NULL] = kill(p);
  return a[0] + a[1] - 7;
}
