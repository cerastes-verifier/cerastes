// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 19: a chain read under a flag that stands directly under a `case` or a `default` label, without braces, keeps the flag; the tail moved into
// the fresh node is closed where the flag is true. Also a `return` directly under a label
// Before item 19 the two moved tails are `permission` at the `CERASTES_UNFOLD`: the link is unset where the flag is false and may be `o`
// Written after S18's first Part U build refused the label form (Audit UL); verifies in both modes
// A written step of another list `o` stands before the read: without one no step has a condition (0073 item 19, 'Where', question 1738)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

int read_in_a_case(struct node *o, struct node *p, int have, int x)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, p == NULL || cerastes_owns_block(p))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (p == NULL || p->next == NULL) {
    free(n);
    return 0;
  }
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  int v = 0;
  switch (x) {
  case 1:
    v = have && n->next->value > 0;
    break;
  default:
    break;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    nodes_dispose(n);
  } else {
    free(n);
  }
  return v;
}

int read_in_default(struct node *o, struct node *p, int have, int x)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
    CERASTES_ENSURES(r, p == NULL || cerastes_owns_block(p))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
  if (p == NULL || p->next == NULL) {
    free(n);
    return 0;
  }
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  int v = 0;
  switch (x) {
  case 1:
    break;
  default:
    v = have ? n->next->value : 0;
    break;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) {
    nodes_dispose(n);
  } else {
    free(n);
  }
  return v;
}

int read_return_in_a_case(struct node *o, struct node *n, int have, int x)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
  if (n->next == NULL) {
    return 0;
  }
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  switch (x) {
  case 1:
    return have && n->next->value > 0;
  case 2:
    return have ? n->next->value : 0;
  default:
    return 0;
  }
}
