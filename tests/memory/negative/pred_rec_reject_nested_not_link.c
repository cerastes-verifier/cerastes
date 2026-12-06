// expect: rejected cerastes-predicate @ L18
// expect: rejected cerastes-predicate @ L23
// expect: rejected cerastes-predicate @ L28
// expect: rejected cerastes-predicate @ L33
// expect: rejected cerastes-predicate @ L38
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 1 (home M8): a nested instance that is not over a link `p->m` of the parameter: a nested instance over the parameter itself, `Q(p)`; `Q(p->a->b)`: two loads; `Q((*p).m)`; `Q(p[0].m)`; an explicit cast of the link: tag `predicate` at each predicate, once
// Pre-registered from audit A1 (probe reader1.c c4, c7, c9, c11, c12), before the fixes land; five rejections, one per predicate (the line of its declaration)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool c_self(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && c_self(n));
}

CERASTES_PREDICATE bool c_two_loads(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && c_two_loads(n->next->next));
}

CERASTES_PREDICATE bool c_star_dot(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && c_star_dot((*n).next));
}

CERASTES_PREDICATE bool c_subscript(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && c_subscript(n[0].next));
}

CERASTES_PREDICATE bool c_cast(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && c_cast((struct node *)n->next));
}

void use_c_self(struct node *n)
    CERASTES_REQUIRES(c_self(n))
{
  (void)n;
}

void use_c_two_loads(struct node *n)
    CERASTES_REQUIRES(c_two_loads(n))
{
  (void)n;
}

void use_c_star_dot(struct node *n)
    CERASTES_REQUIRES(c_star_dot(n))
{
  (void)n;
}

void use_c_subscript(struct node *n)
    CERASTES_REQUIRES(c_subscript(n))
{
  (void)n;
}

void use_c_cast(struct node *n)
    CERASTES_REQUIRES(c_cast(n))
{
  (void)n;
}
