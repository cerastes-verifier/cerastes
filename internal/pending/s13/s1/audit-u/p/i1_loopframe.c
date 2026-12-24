#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK the head open before an ordinary loop that loads it
int i1a(struct stack *s, int k) CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int c = 0;
  if (s->head != NULL) { s->head->value = 1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= c && c <= 1)
  CERASTES_DECREASES(k - i)
  while (i < k) { struct node *p = s->head; c = p == NULL; i = i + 1; }
  if (s->head != NULL) { CERASTES_CHECK(s->head->value == 1); }
  return c;
}
// W
int i1b(struct stack *s, int k) CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int c = 0;
  if (s->head != NULL) { s->head->value = 1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= c && c <= 1)
  CERASTES_DECREASES(k - i)
  while (i < k) { struct node *p = s->head; c = p == NULL; i = i + 1; }
  if (s->head != NULL) { CERASTES_CHECK(s->head->value == 2); }
  return c;
}
// W the loop drops the open head
int i1c(struct stack *s, int k) CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  if (s->head != NULL) { s->head->value = 1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) { s->head = NULL; i = i + 1; }
  return i;
}
