#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack {
  CERASTES_OWNING struct node *head;
  int size;
};

/* a kept walk that starts at a node the statement opened */
int walk_from_link(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  struct node *c = n->next;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    v = c->value > 0;
    c = c->next;
  }
  return v;
}
int walk_from_root(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  struct node *c = n;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    v = c->value > 0;
    c = c->next;
  }
  if (v && n->next->value > 3) {
    v = 2;
  }
  return v;
}
/* a chain under a condition inside the walk */
int inside_walk(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  struct node *c = n;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    v = have && c->next != NULL && c->next->value > 0;
    c = c->next;
  }
  return v;
}
/* the walk's last use of the cursor behind it */
int behind_walk(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  struct node *c = n;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL) {
    if (c->value == k) {
      break;
    }
    c = c->next;
  }
  v = c != NULL && have && c->next != NULL && c->next->value > 0, k = have && n->next != NULL && n->next->value > 1;
  return v + (k > 0);
}
int behind_walk_write(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *c = n;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  while (c->next != NULL) {
    c = c->next;
  }
  int v = have && c->next != NULL && c->next->value > 0;
  v = have && n->next != NULL && n->next->value > 0;
  if (have && n->next != NULL && n->next->value > 0) {
    v = 2;
  }
  return v;
}
