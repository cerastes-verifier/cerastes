#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// W the write into the rest gives a new list (a false alarm would be fine: it ends) -- marker W means an error is expected
void b2a(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next != NULL) { n->next->value = 0; }
    struct node *r = n->next; free(n); n = r;
  }
}
// W the list grows by one each round
void b2b(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) { abort(); }
    m->value = 1;
    m->next = n->next;
    n->next = m;
    n->next->value = 2;
  }
}
// W one off, one on: the length stays
void b2c(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    struct node *m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) { abort(); }
    int v = n->next != NULL ? n->next->value : 0;
    m->value = v;
    m->next = n->next;
    free(n);
    n = m;
  }
}
