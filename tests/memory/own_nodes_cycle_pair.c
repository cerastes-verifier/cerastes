// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2, 5 and 10 (the two-structure form of the retired pin reject_owning_field_mutual.c, now built): `struct A` owns a `struct B` and `struct B` owns a `struct A` (a forward declaration of `B` first): each is a node with one link to the other; `a_new` makes an A with no B, `b_new` takes an A and stores it into its link (the argument's instance becomes the B's held row), the disposers call each other with the implied instance measures of two predicates, and `main` makes, hands over and disposes the pair
// Pre-registered from record 0073 items 1, 2, 5 and 10, the plan's F4 (the retired pin replaced by tests whose forms now verify, and twins), before any run; verifies in both modes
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
    a_dispose(b->a);
    free(b);
  }
}

int main(void)
{
  struct A *a = a_new(1);
  struct B *b = b_new(a, 2);
  b_dispose(b);
  return 0;
}
