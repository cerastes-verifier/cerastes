// expect: rejected cerastes-unsupported_expression @ L21
// mode: c23, c++20
// twin: tests/memory/owning_field_bodiless_chain.c
// Pins: 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663): the frame tie's dominance: `(c || a->b == old(a->b)) && a->b->x == old(a->b->x)` with owning members: the loaded prefix `a->b` is tied only under an `||` (not by a conjunct of a positive `&&` enclosing the deep tie), so for `c != 0` nothing says `a->b` kept its value and the deep tie names two cells; compare the accepted `owning_field_bodiless_chain.c`, whose `&&` ties `a->b` and whose `||` only guards the deep tie by a null test
// Pre-registered from decision 0037 item 12 as narrowed after Audit P (M4.6 session 9, question 663), before any run on the new binary (frozen/p3): rejected cerastes-unsupported_expression at the marked comparison, both modes, and nothing else printed (on frozen/p2 the rule accepts the tie and the program then fails `permission` at L21 in Silicon: the contract is otherwise incomplete without the dominating tie, so the pin is the rule's check coming first, exit 2 rather than exit 1)
#include <cerastes.h>
#include <stdlib.h>

struct leaf {
  int *x CERASTES_OWNING;
  int k;
};

struct mid {
  struct leaf *b CERASTES_OWNING;
  int m;
};

void touch(struct mid *a, int c)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && (c || a->b == cerastes_old(a->b)) && a->b->x == cerastes_old(a->b->x));  // <- here

void mid_destroy(struct mid *a)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
{
  if (a != NULL) {
    if (a->b != NULL) {
      free(a->b->x);
      free(a->b);
    }
    free(a);
  }
}

int use(void)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct mid *a = (struct mid *)calloc(1, sizeof(struct mid));
  if (a == NULL) {
    return -1;
  }
  a->b = (struct leaf *)calloc(1, sizeof(struct leaf));
  if (a->b != NULL) {
    a->b->x = (int *)malloc(sizeof(int));
    if (a->b->x != NULL) {
      *a->b->x = 1;
    }
  }
  touch(a, 1);
  mid_destroy(a);
  return 0;
}
