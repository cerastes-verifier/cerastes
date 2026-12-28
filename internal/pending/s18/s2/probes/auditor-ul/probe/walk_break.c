// expect: verified
// mode: c23, c++20
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int w_true(struct node *h, int have)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  int v = 0;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  while (1) {
    v = have && c->next != NULL && c->next->value > 0;
    if (!v) break;
    if (c->next == NULL) break;
    c = c->next;
  }
  return v;
}

int w_for(struct node *h, int have)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  int v = 0;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  for (;;) {
    if (have && c->next != NULL && c->next->value > 0) v = 1;
    if (!(c->next != NULL)) break;
    c = c->next;
  }
  return v;
}

int w_direct(struct node *h, int have)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  int v = 0;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  for (;;) {
    if (!(have && c->next != NULL && c->next->value > 0)) break;
    c = c->next;
  }
  return v;
}

int w_while(struct node *h, int have)
    CERASTES_REQUIRES(h != NULL && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(r, h == NULL || cerastes_owns_block(h))
{
  struct node *c = h;
  int v = 0;
  CERASTES_INVARIANT((c == NULL || cerastes_owns_block(c)) && c != NULL)
  while (c->next != NULL) {
    v = have && c->next->value > 0;
    if (!v) break;
    c = c->next;
  }
  return v;
}
