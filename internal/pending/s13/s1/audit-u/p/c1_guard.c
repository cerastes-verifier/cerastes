#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK a null holder behind a test
int c1a(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  return s->head != NULL && s->head->value > 0;
}
// W the head may be null
int c1b(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  return s->head->value;
}
// W a holder that the function does not own
int c1c(struct stack *s) { return s->head->value; }
// W a node that the function does not own
int c1d(struct node *n) { return n->next->value; }
// W an uninitialized node pointer
int c1e(void) { struct node *n; return n->next->value; }
// W an uninitialized holder pointer
int c1f(void) { struct stack *s; return s->head->value; }
// W a null holder
int c1g(void) { struct stack *s = NULL; return s->head->value; }
// W a null node
int c1h(void) { struct node *n = NULL; return n->next->value; }
// W the head was never written, two other lists held
int c1i(struct node *a, struct node *b) CERASTES_REQUIRES(L(a) && L(b)) CERASTES_ENSURES(r, L(a) && L(b)) {
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) { abort(); }
  int v = s->head->value;
  free(s);
  return v;
}
// OK the same behind a false flag, both lists handed back
int c1j(struct node *a, struct node *b, bool have) CERASTES_REQUIRES(L(a) && L(b)) CERASTES_ENSURES(r, L(a) && L(b)) {
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) { abort(); }
  struct node *h = NULL;
  if (have) { h = (struct node *)malloc(sizeof(struct node)); if (h == NULL) { abort(); } h->next = NULL; h->value = 3; s->head = h; }
  int v = have ? s->head->value : 0;
  if (have) { CERASTES_CHECK(v == 3); }
  if (have) { free(h); }
  free(s);
  return v;
}
// OK the same with a list whose nodes are read afterwards
int c1k(struct node *a, bool have) CERASTES_REQUIRES(L(a) && a != NULL) CERASTES_ENSURES(r, L(a)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  if (have) { n->next = NULL; }
  a->value = 4;
  int v = have && n->next != NULL && n->next->next != NULL ? n->next->next->value : 0;
  CERASTES_CHECK(a->value == 4);
  free(n);
  return v;
}
