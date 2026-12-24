#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// W the link never written, three other lists and a tree held
int j1a(struct node *a, struct node *b, struct node *c, struct tree *t) CERASTES_REQUIRES(L(a) && L(b) && L(c) && L(t)) CERASTES_ENSURES(r, L(a) && L(b) && L(c) && L(t)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  int v = n->next->next->value;
  free(n);
  return v;
}
// OK behind a flag, all of them handed back
int j1b(struct node *a, struct node *b, struct node *c, bool have) CERASTES_REQUIRES(L(a) && L(b) && L(c)) CERASTES_ENSURES(r, L(a) && L(b) && L(c)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  if (have) { n->next = NULL; }
  int v = have && n->next != NULL && n->next->next != NULL ? n->next->next->value : 0;
  free(n);
  return v;
}
// W an unset link that is written through
void j1c(struct node *a) CERASTES_REQUIRES(L(a) && a != NULL) CERASTES_ENSURES(L(a)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->next->value = 5;
  free(n);
}
// W free of an unset link
void j1d(struct node *a) CERASTES_REQUIRES(L(a) && a != NULL) CERASTES_ENSURES(L(a)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  free(n->next);
  free(n);
}
