// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a loop over an `owning` list while the cell `*m` and its instance stay in the frame
// Written for record 0076 item 23 from Audit B2's probe j01 (test-mutator-c)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct item {
  struct item *next;
  int x;
};

CERASTES_PREDICATE bool items(struct item *m);

CERASTES_PURE int items_count(struct item *n)
    CERASTES_REQUIRES(items(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(items(n))
{
  return cerastes_unfolding(items(n), n == NULL ? 0 : 1 + items_count(n->next));
}

CERASTES_PREDICATE bool items(struct item *m)
{
  return m == NULL || (cerastes_owns_block(m) && items(m->next) && items_count(m->next) < INT_MAX);
}

void f(struct item **m)
    CERASTES_REQUIRES(cerastes_owns(*m) && items(*m) && items_count(*m) == 0)
    CERASTES_ENSURES(cerastes_owns(*m) && items(*m) && items_count(*m) == 0)
{
  (void)m;
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
  CERASTES_CHECK(1 == 2);
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int main(void)
{
  struct item *a = NULL;
  CERASTES_FOLD(items(a));
  f(&a);
  [[maybe_unused]] struct item *b = a;
  CERASTES_UNFOLD(items(b));
  return 0;
}
