#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>
struct node {
  struct node *next;
  int value;
};
CERASTES_PREDICATE bool nodes(struct node *n);
CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}
CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}
static inline void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = *n;
  node->next = first;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  *n = node;
}
static inline void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}
static inline void dispose_ref(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && *n == NULL)
{
  struct node *first = *n;
  nodes_dispose(first);
  *n = NULL;
}
struct on {
  CERASTES_OWNING struct on *next;
  int value;
};
struct st {
  CERASTES_OWNING struct on *head;
  int size;
};
static inline void on_free(struct on *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct on *next = n->next;
    free(n);
    n = next;
  }
}
static inline struct on *on_new(int v, struct on *next)
    CERASTES_REQUIRES(next == NULL || cerastes_owns_block(next))
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct on *n = (struct on *)malloc(sizeof(struct on));
  if (n == NULL) {
    abort();
  }
  n->next = next;
  n->value = v;
  return n;
}
static inline struct on *mk3(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct on *c1 = on_new(1, NULL);
  struct on *c2 = on_new(2, c1);
  return on_new(3, c2);
}
struct tn {
  CERASTES_OWNING struct tn *left;
  CERASTES_OWNING struct tn *right;
  int value;
};
static inline struct tn *mkt(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct tn *n = (struct tn *)malloc(sizeof(struct tn));
  if (n == NULL) {
    abort();
  }
  n->left = NULL;
  n->right = NULL;
  n->value = 0;
  return n;
}
static inline void tn_free(struct tn *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tn_free(t->left);
    tn_free(t->right);
    free(t);
  }
}
