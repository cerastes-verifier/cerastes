// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 19, the ways out where the condition is not put in front of the opening: the link is set to a null pointer when the node is made, the flag
// is copied into a local, or the read stands in an `if` of its own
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

int null_at_birth(struct node *o, struct node *p, int have)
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
  n->next = NULL;
  n->value = have != 0;
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  int v = n->value != 0 && n->next->value > 0;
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

int copy_of_memory(struct node *o, struct node *p, int have)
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
  n->value = have != 0;
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  bool h = n->value != 0;
  int v = h && n->next->value > 0;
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

int copy_of_address_taken(struct node *o, struct node *p, int have)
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
  int *q = &have;
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  int h = *q;
  int v = h && n->next->value > 0;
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

int copy_of_written(struct node *o, struct node *p, int have)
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
  int taken = have;
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  int h = have;
  have = h && n->next->value > 0;
  int v = have;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (taken) {
    nodes_dispose(n);
  } else {
    free(n);
  }
  return v;
}

int own_if_of_memory(struct node *o, struct node *p, int have)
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
  n->value = have != 0;
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  int v = 0;
  if (n->value != 0) {
    v = n->next->value > 0;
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

int own_if_of_written(struct node *o, struct node *p, int have)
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
  int taken = have;
  if (have) {
    n->next = p->next;
    p->next = NULL;
  }
  if (have) {
    have = n->next->value > 0;
  }
  int v = have;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (taken) {
    nodes_dispose(n);
  } else {
    free(n);
  }
  return v;
}
