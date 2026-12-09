// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 10 (a cycle of THREE structures: `ring_a` owns `ring_b` owns `ring_c` owns `ring_a`; every traversal of the owning graph must end on a cycle of any length, audit C): three node predicates nesting in a ring, three constructors that take the structure their link points to, and three disposers calling each other: one recursion cycle through three predicates, each with the implied instance measure over its own parameter; `main` builds `b -> c -> a` and disposes it
// Pre-registered from record 0073 items 1, 2 and 10 and S59 (m)'s two-predicate cycle extended to three, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct ring_b;
struct ring_c;

struct ring_a {
  CERASTES_OWNING struct ring_b *next;
  int v;
};

struct ring_b {
  CERASTES_OWNING struct ring_c *next;
  int v;
};

struct ring_c {
  CERASTES_OWNING struct ring_a *next;
  int v;
};

struct ring_a *ring_a_new(int v)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct ring_a *a = (struct ring_a *)malloc(sizeof(struct ring_a));
  if (a == NULL) {
    abort();
  }
  a->next = NULL;
  a->v = v;
  return a;
}

struct ring_b *ring_b_new(struct ring_c *c, int v)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct ring_b *b = (struct ring_b *)malloc(sizeof(struct ring_b));
  if (b == NULL) {
    abort();
  }
  b->next = c;
  b->v = v;
  return b;
}

struct ring_c *ring_c_new(struct ring_a *a, int v)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct ring_c *c = (struct ring_c *)malloc(sizeof(struct ring_c));
  if (c == NULL) {
    abort();
  }
  c->next = a;
  c->v = v;
  return c;
}

void ring_b_dispose(struct ring_b *b)
    CERASTES_REQUIRES(b == NULL || cerastes_owns_block(b));

void ring_c_dispose(struct ring_c *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c));

void ring_a_dispose(struct ring_a *a)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
{
  if (a != NULL) {
    ring_b_dispose(a->next);
    free(a);
  }
}

void ring_b_dispose(struct ring_b *b)
    CERASTES_REQUIRES(b == NULL || cerastes_owns_block(b))
{
  if (b != NULL) {
    ring_c_dispose(b->next);
    free(b);
  }
}

void ring_c_dispose(struct ring_c *c)
    CERASTES_REQUIRES(c == NULL || cerastes_owns_block(c))
{
  if (c != NULL) {
    ring_a_dispose(c->next);
    free(c);
  }
}

int main(void)
{
  struct ring_a *a = ring_a_new(1);
  struct ring_c *c = ring_c_new(a, 2);
  struct ring_b *b = ring_b_new(c, 3);
  ring_b_dispose(b);
  return 0;
}
