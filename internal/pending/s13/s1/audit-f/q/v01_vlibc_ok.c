#include <vlibc/stdlib.h>
#include <cerastes.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
void f(void)
{ int *w = (int *)vlibc_malloc(sizeof(int)); if (w != NULL) { *w = 1; vlibc_free(w); }
  struct node *a = (struct node *)malloc(sizeof *a); struct node *b = (struct node *)malloc(sizeof *b); struct node *c = (struct node *)malloc(sizeof *c);
  if (a == NULL || b == NULL || c == NULL) abort();
  a->next = b; b->next = c; c->next = NULL; a->value = 1; b->value = 2; c->value = 3;
  take(a);
  abort();
}
void g(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) abort();
  struct node *k = m->next; if (k == NULL) abort();
  k->value = 1; m->next = k->next; k->next = m; n->next = k;
  take(n);
  abort();
}
