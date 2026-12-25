#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
#define OWN(p) (p == NULL || cerastes_owns_block(p))
struct holder { CERASTES_OWNING struct node *head; int n; };
int geti(const int *q) CERASTES_REQUIRES(cerastes_readable(q)) CERASTES_ENSURES(cerastes_readable(q)) { return *q; }
void r01_goto_after(struct node *h, int k) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) { c = c->next; }
  if (k) goto out;
  k = 1;
out:
  return;
}
void r02_other_var(struct node *h, struct node *o) CERASTES_REQUIRES(OWN(h) && o != NULL && OWN(o)) CERASTES_ENSURES(OWN(h) && OWN(o))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(o) && o != NULL)
  while (c->next != NULL) { c = c->next; }
}
void r03_two_ptrs(struct node *h, struct node *o) CERASTES_REQUIRES(OWN(h) && o != NULL && OWN(o)) CERASTES_ENSURES(OWN(h) && OWN(o))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL && c->value != o->value) { c = c->next; }
}
void r04_do(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  do { if (c->next != NULL) c = c->next; } while (c->next != NULL);
}
void r05_inner_cond(struct node *h) CERASTES_REQUIRES(OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  while (c != NULL) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i)
    while (i < c->value) i++;
    c = c->next;
  }
}
void r06_assign_cursor(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while ((c = c->next) != NULL) { }
}
void r07_assign_other(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  struct node *x;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while ((x = c->next) != NULL) { c = x; }
}
void r08_store_link(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while ((c->next = NULL) != NULL) { c = c->next; }
}
void r09_not_advanced(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->value > 0) { c->value--; }
}
void r10_two_links(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL && c->next->next != NULL) { c = c->next->next; }
}
void r11_for_step_two(struct node *h, struct node *o) CERASTES_REQUIRES(OWN(h) && o != NULL && OWN(o)) CERASTES_ENSURES(OWN(h) && OWN(o))
{
  int s = 0;
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c))
  for (; c != NULL; s = o->value, c = c->next) { }
}
void r12_free(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) { struct node *x = c->next; free(c); c = x; }
  free(c);
}
void r13_addr_later(struct node *h) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  while (c->next != NULL) { c = c->next; }
  struct node **q = &c;
  *q = NULL;
}
void r14_goto_before(struct node *h, int k) CERASTES_REQUIRES(h != NULL && OWN(h)) CERASTES_ENSURES(OWN(h))
{
  if (k) goto out;
  struct node *c = h;
  CERASTES_INVARIANT(OWN(c) && c != NULL)
  for (; c->next != NULL; c = c->next) { }
out:
  return;
}
