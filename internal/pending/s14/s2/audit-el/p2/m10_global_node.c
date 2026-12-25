#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
int total = 0;
int f(struct node *h)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h))
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h))
{ touch(h); total = 3; return total; }
int main(void) {
  struct node *p = malloc(sizeof *p);
  if (p == NULL) { return 1; }
  p->next = NULL; p->value = 1;
  int k = f(p);
  free(p->next == NULL ? p : p);
  return k == 3 ? 0 : 1;
}
