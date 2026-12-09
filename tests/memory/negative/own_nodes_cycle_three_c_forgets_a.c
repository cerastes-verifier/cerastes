// expect: error leak @ L95
// mode: c23, c++20
// twin: tests/memory/own_nodes_cycle_three.c
// Pins: 0073 item 12 (leaks across a ring of three): `ring_c_dispose` frees the C without disposing its A: the A's instance is held at the end: one `leak` at the closing brace
// Pre-registered from record 0073 items 12, before any run; one error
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
    free(c);
  }
}  // <- here

int main(void)
{
  struct ring_a *a = ring_a_new(1);
  struct ring_c *c = ring_c_new(a, 2);
  struct ring_b *b = ring_b_new(c, 3);
  ring_b_dispose(b);
  return 0;
}
