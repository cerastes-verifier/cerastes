#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};
// holds for no finite list: no null case
CERASTES_PREDICATE bool ring(struct node *n)
{
  return cerastes_owns_block(n) && ring(n->next);
}
CERASTES_PURE int never(struct node *n)
    CERASTES_REQUIRES(ring(n))
    CERASTES_ENSURES(r, r == 7 && r == 8)
{
  return cerastes_unfolding(ring(n), never(n->next));
}
// verifies: its requires holds for no list; the two callers below must not get there
int boom(struct node *n)
    CERASTES_REQUIRES(ring(n))
    CERASTES_ENSURES(r, r == 0 && r == 1)
{
  CERASTES_CHECK(never(n) == 7);
  abort();
}
int self_bad(void)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    return 0;
  }
  n->value = 0;
  n->next = n;
  CERASTES_FOLD(ring(n));
  return boom(n);
}
int pair_bad(void)
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  if (a == NULL) {
    return 0;
  }
  struct node *b = (struct node *)malloc(sizeof(struct node));
  if (b == NULL) {
    free(a);
    return 0;
  }
  a->value = 0;
  b->value = 0;
  a->next = b;
  b->next = a;
  CERASTES_FOLD(ring(a));
  CERASTES_FOLD(ring(b));
  return boom(a);
}
int main(void)
{
  return 0;
}
