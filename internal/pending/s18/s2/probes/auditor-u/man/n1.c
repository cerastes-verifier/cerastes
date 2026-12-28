#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack {
  CERASTES_OWNING struct node *head;
  int size;
};
void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
/* conditions that item 19 drops though they read plain locals: a correct program, the old alarm stays */
int kept_alarm(struct node *o, struct node *p, int have, int k)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
    CERASTES_REQUIRES(0 <= have && have <= 1)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, p == NULL || cerastes_owns_block(p))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (p == NULL || p->next == NULL) {
    free(n);
    return 0;
  }
  if (have + 1 == 2) {
    n->next = p->next;
    p->next = NULL;
  }
  int v = have + 1 == 2 && n->next->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    nodes_dispose(n);
  } else {
    free(n);
  }
  return v;
}
int bool_against_one(struct node *o, struct node *p, _Bool have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, p == NULL || cerastes_owns_block(p))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (p == NULL || p->next == NULL) {
    free(n);
    return 0;
  }
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  int v = have == 1 && n->next->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    nodes_dispose(n);
  } else {
    free(n);
  }
  return v;
}
