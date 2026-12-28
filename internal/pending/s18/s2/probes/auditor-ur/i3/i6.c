#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
struct stack { CERASTES_OWNING struct node *head; int size; };
int switch_loop(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  struct node *m = n->next;
  int v = have && n->next->value > 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && (i <= k || k < 0))
  CERASTES_DECREASES(k - i)
  while (i < k) {
    switch (m->value) {
    case 1:
      v = 1;
      break;
    default:
      v = 2;
    }
    i = i + 1;
  }
  return v;
}
int store_link(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  struct node **pp = &n->next;
  v = (*pp)->value;
  return v;
}
int cond_form(struct node *n, struct node *m, int have, int c)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((m == NULL || cerastes_owns_block(m)) && m != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, m == NULL || cerastes_owns_block(m))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));
  if (n->next == NULL) {
    return 0;
  }
  m->value = 1;
  int v = have && n->next->value > 0;
  v = (c ? n->next : m)->value;
  return v;
}
