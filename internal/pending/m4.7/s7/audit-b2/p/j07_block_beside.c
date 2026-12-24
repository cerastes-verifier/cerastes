#include <cerastes.h>
#include <stdlib.h>
#include <limits.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct item { struct item *next; int x; };
CERASTES_PREDICATE bool items(struct item *m);
CERASTES_PURE int items_count(struct item *n) CERASTES_REQUIRES(items(n)) CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX) CERASTES_DECREASES(items(n))
{ return cerastes_unfolding(items(n), n == NULL ? 0 : 1 + items_count(n->next)); }
CERASTES_PREDICATE bool items(struct item *m) { return m == NULL || (cerastes_owns_block(m) && items(m->next) && items_count(m->next) < INT_MAX); }
void f(struct item **m)
    CERASTES_REQUIRES(cerastes_owns(*m) && items(*m) && items_count(*m) < 5)
    CERASTES_ENSURES(cerastes_owns(*m) && items(*m))
{
  int *q = (int *)malloc(sizeof(int)); if (q == NULL) { abort(); }
  *q = 3;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*m) && items(*m) && 0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) { ++i; }
  CERASTES_CHECK(*q == 3);
  free(q);
}
int main(void) { struct item *a = NULL; CERASTES_FOLD(items(a)); f(&a); struct item *b = a; CERASTES_UNFOLD(items(b)); return 0; }
