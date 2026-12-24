#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
struct node *split(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
  CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && (r == NULL || cerastes_owns_block(r)))
{ if (n == NULL) return NULL;
  struct node *m = n->next; if (m == NULL) return NULL;
  struct node *k = m->next;
  if (k != NULL) { k->value = 1; }
  m->next = NULL;
  return k;
}
struct node *split_bad(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
  CERASTES_ENSURES(r, (n == NULL || cerastes_owns_block(n)) && (r == NULL || cerastes_owns_block(r)))
{ if (n == NULL) return NULL;
  struct node *m = n->next; if (m == NULL) return NULL;
  struct node *k = m->next;
  if (k != NULL) { k->value = 1; }
  return k; // k is still in n's list
}
