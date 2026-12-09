// expect: error leak @ L64
// mode: c23, c++20
// twin: tests/memory/own_nodes_cycle_pair.c
// Pins: 0073 item 12 (the twin of the retired pin's replacement): `b_dispose` frees the B without disposing its A: the A's instance is held at the end: one `leak` at the closing brace (the nodes `b` owns)
// Pre-registered from record 0073 items 12 and F4, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct B;

struct A {
  CERASTES_OWNING struct B *b;
  int k;
};

struct B {
  CERASTES_OWNING struct A *a;
  int m;
};

struct A *a_new(int k)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct A *a = (struct A *)malloc(sizeof(struct A));
  if (a == NULL) {
    abort();
  }
  a->b = NULL;
  a->k = k;
  return a;
}

struct B *b_new(struct A *a, int m)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct B *b = (struct B *)malloc(sizeof(struct B));
  if (b == NULL) {
    abort();
  }
  b->a = a;
  b->m = m;
  return b;
}

void b_dispose(struct B *b)
    CERASTES_REQUIRES(b == NULL || cerastes_owns_block(b));

void a_dispose(struct A *a)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
{
  if (a != NULL) {
    b_dispose(a->b);
    free(a);
  }
}

void b_dispose(struct B *b)
    CERASTES_REQUIRES(b == NULL || cerastes_owns_block(b))
{
  if (b != NULL) {
    free(b);
  }
}  // <- here

int main(void)
{
  struct A *a = a_new(1);
  struct B *b = b_new(a, 2);
  b_dispose(b);
  return 0;
}
