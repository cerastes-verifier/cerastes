#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct cell { int x; };
CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}
int user_only(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 1;
  CERASTES_FOLD(cell(c));
  int v = have && n->next != NULL && n->next->value > 0;
  CERASTES_UNFOLD(cell(c));
  free(c);
  return v;
}
int user_and_node(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 1;
  CERASTES_FOLD(cell(c));
  int v = have && n->next != NULL && n->next->value > 0;
  CERASTES_UNFOLD(cell(c));
  free(c);
  CERASTES_UNFOLD(cerastes_owns_block(n));
  return v;
}
int kept_written(struct node *n, int have)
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
  CERASTES_UNFOLD(cerastes_owns_block(n));
  return v;
}
int kept_none(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  struct node *c = n;
  CERASTES_INVARIANT(c == NULL || cerastes_owns_block(c))
  while (c != NULL && (have || c->value > 3)) {
    v = have && c->next != NULL && c->next->value > 0;
    c = c->next;
  }
  return v;
}
