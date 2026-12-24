#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
void f(void)
{ struct node *a = malloc(sizeof *a); struct node *b = malloc(2 * sizeof *b);
  if (a == NULL || b == NULL) abort();
  b[0].next = NULL; b[0].value = 1; b[1].next = NULL; b[1].value = 2;
  a->next = b; a->value = 1;
  take(a);
  abort();
}
void g(void)
{ struct node *b = malloc(2 * sizeof *b);
  if (b == NULL) abort();
  b[0].next = NULL; b[0].value = 1; b[1].next = NULL; b[1].value = 2;
  take(b);
  abort();
}
