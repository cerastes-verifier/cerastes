#include "pre.h"
// two local lists: o a node of its own, folded; n a node whose link is written only where `have` (then a fresh node c is moved into it)
#define MAKE \
  struct node *o = (struct node *)malloc(sizeof(struct node)); if (o == NULL) { abort(); } \
  o->next = NULL; o->value = 1; CERASTES_FOLD(cerastes_owns_block(o)); \
  struct node *n = (struct node *)malloc(sizeof(struct node)); if (n == NULL) { abort(); } \
  n->value = 1; \
  if (have) { struct node *c = (struct node *)malloc(sizeof(struct node)); if (c == NULL) { abort(); } \
    c->next = NULL; c->value = 5; n->next = c; }
#define DROP \
  if (have) { free(n->next); } free(n); free(o)
