#include "common.h"
int walk(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(r, 0 <= r && r <= 5)
{ int c = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= c && c <= 5) CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    if (n->next != NULL && n->next->value < 0 && c < 5) { c++; }
    if (n->next != NULL && n->next->next != NULL) { n->next->next->value = n->next->value; }
    struct node *k = n->next; free(n); n = k; }
  return c; }
int nested(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(r, 0 <= r && r <= 5)
{ int c = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= c && c <= 5) CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
  while (n != NULL) { int i = 0;
    CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
    while (i < 3) { if (n != NULL && n->next != NULL) n->next->value = i; switch (n == NULL ? 0 : n->value) { case 1: n->value = 2; } i++; }
    if (n != NULL) { struct node *k = n->next; free(n); n = k; } else return c; }
  return c; }
struct node *build(struct node *h) CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h)) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{ int i = 0;
  CERASTES_INVARIANT((h == NULL || cerastes_owns_block(h)) && 0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct node *a = (struct node *)malloc(sizeof(struct node)); if (a == NULL) return h; a->next = h; a->value = i;
    if (a->next != NULL) { a->next->value = 3; if (a->next->next != NULL) a->next->next->value = 4; }
    h = a; i++; }
  do { if (h != NULL && h->next != NULL) h->next->value = 9; } while (0);
  return h; }
int hold_once(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ do { if (s->head != NULL) s->head->value = 9; else break; if (s->head->next == NULL) break; s->head->next->value = 1; } while (0); return 0; }
