#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};
struct on {
  CERASTES_OWNING struct on *next;
  int value;
};
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int cnt(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= 2147483647)
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + cnt(n->next));
}
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && cnt(n->next) < 2147483647);
}
CERASTES_PURE int head(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}
void dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(cnt(n))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *t = n->next;
    free(n);
    n = t;
  }
  CERASTES_UNFOLD(nodes(n));
}
// reads through a member's address while the node is folded
int read_folded_bad(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(n))
{
  if (n == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(nodes(n));
  int *v = &n->value;
  CERASTES_FOLD(nodes(n));
  return *v;
}
// the address survives the list
int after_dispose_bad(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  if (n == NULL) {
    dispose(n);
    return 0;
  }
  CERASTES_UNFOLD(nodes(n));
  int *v = &n->value;
  CERASTES_FOLD(nodes(n));
  dispose(n);
  return *v;
}
// a write through the address while the instance is open changes the getter's value
void getter_bad(struct node *n)
    CERASTES_REQUIRES(nodes(n) && head(n) == 1)
    CERASTES_ENSURES(nodes(n) && head(n) == 1)
{
  if (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    int *v = &n->value;
    *v = 2;
    CERASTES_FOLD(nodes(n));
  }
}
void getter_ok(struct node *n)
    CERASTES_REQUIRES(nodes(n) && head(n) == 1)
    CERASTES_ENSURES(nodes(n) && head(n) == 1)
{
  if (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    int *v = &n->value;
    *v = 1;
    CERASTES_FOLD(nodes(n));
  }
}
// the second node's address, and the first is given away
int second_bad(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  int *v = NULL;
  if (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    struct node *m = n->next;
    if (m != NULL) {
      CERASTES_UNFOLD(nodes(m));
      v = &m->value;
      CERASTES_FOLD(nodes(m));
    }
    CERASTES_FOLD(nodes(n));
  }
  dispose(n);
  return v != NULL ? *v : 0;
}
int main(void)
{
  return 0;
}
