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
{ struct node *a = (struct node *)malloc(sizeof *a); struct node *b = (struct node *)vlibc_malloc(sizeof *b);
  if (a == NULL || b == NULL) abort();
  a->next = b; b->next = NULL; a->value = 1; b->value = 2;
  take(a);
  abort();
}
void g(void)
{ struct node *b = (struct node *)vlibc_malloc(sizeof *b);
  if (b == NULL) abort();
  b->next = NULL; b->value = 2;
  take(b);
  abort();
}
