// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 19: the condition is a comparison, a comparison with a negated constant, and a ghost local in a `CERASTES_CHECK`
// Before item 19 the same program is `permission` at the `CERASTES_UNFOLD`: the link is unset where the flag is false and may be `o`
// Pre-registered from record 0073 item 19 (S18), before any run on Part U's build; verifies in both modes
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

int positive_flag(struct node *o, struct node *p, int k)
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
  if (k > 0) {
    n->next = p->next;
    p->next = NULL;
  }
  int v = k > 0 && n->next->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (k > 0) {
    nodes_dispose(n);
  } else {
    free(n);
  }
  return v;
}

int negative_bound(struct node *o, struct node *p, int k)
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
  if (k > -1) {
    n->next = p->next;
    p->next = NULL;
  }
  int v = k > -1 && n->next->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (k > -1) {
    nodes_dispose(n);
  } else {
    free(n);
  }
  return v;
}

int ghost_flag(struct node *o, struct node *p, int have)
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
  CERASTES_GHOST(int g = have);
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  CERASTES_CHECK(!g || n->next->value == n->next->value);
  int v = 0;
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
