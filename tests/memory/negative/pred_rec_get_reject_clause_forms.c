// expect: rejected cerastes-predicate @ L37
// expect: rejected cerastes-predicate @ L42
// expect: rejected cerastes-predicate @ L47
// expect: rejected cerastes-predicate @ L52
// expect: rejected cerastes-predicate @ L57
// mode: c23, c++20
// twin: tests/memory/pred_rec_get_nodes.c
// Pins: 0070 item 1 (audit B issue 2; home M8): value clauses that are not `e1 op e2` over integer constants and one application: `nodes_count(b->head) < 5U` a constant with a conversion (`< 5U`: the clause is compared in `unsigned`, an obligation on the getter's value); `(short)nodes_count(b->head) < 5` a conversion of the getter's value (`(short)nodes_count(...)`: the cast has an obligation); `(nodes_count(b->head) < 5) == 1` a comparison compared with a constant (`(g < c) == 1`: the operand is not the getter or a constant); `b->head != NULL` a pointer comparison (a read of a member); `0 <= nodes_count(b->head) < 5` a chained comparison (`0 <= g < 5` is `(0 <= g) < 5`: its left operand is a comparison)
// Pre-registered from record 0070 items 1 and 8 and audit B, before any run; five rejections: `predicate` at each wrapper predicate `box_*` (the nested predicate `nodes` and its own clause are fine; each wrapper is used in a `requires` below, since a predicate is read where it is used: corrected by hand after the first run, question 160) (tags and lines are the audit's probe outputs at snapshot 5376f154: the first run after the fixes corrects them by hand)
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

struct box {
  struct node *head;
};

CERASTES_PREDICATE bool box_unsigned(struct box *b)  // <- here
{
  return cerastes_owns_block(b) && nodes(b->head) && nodes_count(b->head) < 5U;
}

CERASTES_PREDICATE bool box_cast(struct box *b)  // <- here
{
  return cerastes_owns_block(b) && nodes(b->head) && (short)nodes_count(b->head) < 5;
}

CERASTES_PREDICATE bool box_eq_true(struct box *b)  // <- here
{
  return cerastes_owns_block(b) && nodes(b->head) && (nodes_count(b->head) < 5) == 1;
}

CERASTES_PREDICATE bool box_pointer(struct box *b)  // <- here
{
  return cerastes_owns_block(b) && nodes(b->head) && b->head != NULL;
}

CERASTES_PREDICATE bool box_chain(struct box *b)  // <- here
{
  return cerastes_owns_block(b) && nodes(b->head) && 0 <= nodes_count(b->head) < 5;
}

void use_box_unsigned(struct box *b)
    CERASTES_REQUIRES(box_unsigned(b))
{
  (void)b;
}

void use_box_cast(struct box *b)
    CERASTES_REQUIRES(box_cast(b))
{
  (void)b;
}

void use_box_eq_true(struct box *b)
    CERASTES_REQUIRES(box_eq_true(b))
{
  (void)b;
}

void use_box_pointer(struct box *b)
    CERASTES_REQUIRES(box_pointer(b))
{
  (void)b;
}

void use_box_chain(struct box *b)
    CERASTES_REQUIRES(box_chain(b))
{
  (void)b;
}
