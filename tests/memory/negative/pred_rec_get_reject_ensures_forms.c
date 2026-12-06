// expect: rejected cerastes-unsupported_annotation @ L21
// expect: rejected cerastes-unsupported_annotation @ L28
// expect: rejected cerastes-unsupported_annotation @ L35
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 8 (the getter's `ensures` is a conjunction of comparisons of `r` and integer constants; home M8 for the rest): a disjunction, an operation on `r`, a clause that does not mention `r`
// Pre-registered from record 0070 item 8, before any run; three rejections: `unsupported_annotation` at each `ensures` line (edg-backend report 6: at the clause line)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int bound_or(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, r < 0 || r > 5)  // <- here
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}

CERASTES_PURE int bound_arith(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, r * 2 > 0)  // <- here
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}

CERASTES_PURE int bound_param(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, n != NULL)  // <- here
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value);
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  (void)n;
}
