#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
void f(struct node *n, int c) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  k->value = 1;
  struct node *p = c ? m : k;
  n->next = p; // c == 0 drops m
  take(n);
  abort();
}
int g(struct node *n, int c) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{ struct node *m = n->next; if (m == NULL) return 0;
  struct node *k = m->next; if (k == NULL) return 0;
  k->value = 1;
  struct node *p = c ? m : k;
  n->next = p; // c == 0 drops m: leak
  return 1;
}
