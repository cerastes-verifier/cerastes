#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
struct node *mk2(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{ struct node *a = malloc(sizeof *a); if (a == NULL) return NULL;
  struct node *b = malloc(sizeof *b); if (b == NULL) { free(a); return NULL; }
  a->next = b; b->next = NULL; a->value = 1; b->value = 2;
  return a;
}
struct node *mk2_wrong(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{ struct node *a = malloc(sizeof *a); if (a == NULL) return NULL;
  struct node *b = malloc(sizeof *b); if (b == NULL) { free(a); return NULL; }
  a->next = b; b->next = a; a->value = 1; b->value = 2;
  return a;
}
