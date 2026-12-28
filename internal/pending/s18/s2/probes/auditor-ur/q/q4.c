#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack { CERASTES_OWNING struct node *head; int size; };
int look(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return n != NULL ? n->value : 0;
}
int by_global(struct stack *s, int have)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (have) {
    n->next = NULL;
  }
  int v = have && n->next != NULL && n->next->value > 0;
  free(n);
  v = look(s->head);
  return v;
}
int by_pointer(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (have) {
    n->next = NULL;
  }
  int v = have && n->next != NULL && n->next->value > 0;
  free(n);
  int (*fp)(struct node *) = look;
  v = fp(o);
  return v;
}
