#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK a switch behind a case label, each over a node
int d5a(struct node *n, int k) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int c = 0;
  switch (k) {
    case 0:
      switch (n->value) { case 1: c = 1; break; default: break; }
      break;
    case 1:
    case 2:
      if (n->next != NULL) {
        switch (n->next->value) { case 1: c = 2; break; default: n->next->value = 1; break; }
      }
      // fall through is not used
      break;
    default: break;
  }
  return c;
}
// W the switch reads a null link behind a label
int d5b(struct node *n, int k) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int c = 0;
  switch (k) {
    case 0:
    case 2:
      switch (n->next->value) { case 1: c = 2; break; default: break; }
      break;
    default: break;
  }
  return c;
}
// OK switch over a holder's chain
int d5c(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  switch (s->head->value) { case 1: s->head->value = 2; return s->head->value; default: return 0; }
}
// W the same with a wrong value
int d5d(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s) && 0 <= r && r <= 1) {
  switch (s->head->value) { case 1: s->head->value = 2; return s->head->value; default: return 0; }
}
