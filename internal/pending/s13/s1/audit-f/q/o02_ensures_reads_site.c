#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
struct node *cut(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
  CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(r) && r->next == NULL && r->value == 9 && s->head != NULL)
{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  m->next = k->next; k->next = NULL; k->value = 9;
  return k;
}
struct node *cut_bad(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
  CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(r) && r->next == NULL && r->value == 9 && s->head != NULL)
{ struct node *h = s->head; struct node *m = h->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  if (k->next != NULL) abort();
  k->value = 9;
  return k; // still linked
}
