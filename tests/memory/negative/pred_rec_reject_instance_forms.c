// expect: rejected cerastes-unsupported_annotation @ L38
// expect: rejected cerastes-unsupported_annotation @ L43
// expect: rejected cerastes-unsupported_annotation @ L49
// expect: rejected cerastes-unsupported_statement @ L58
// expect: rejected cerastes-unsupported_statement @ L63
// expect: rejected cerastes-unsupported_statement @ L69
// mode: c23, c++20
// twin: tests/memory/pred_rec_stack.c
// Pins: 0070 items 2, 4, 6 (home M8): an instance over a global, a loaded pointer or an offset in a contract (`unsupported_annotation`), a `fold` over a loaded pointer or a global, and an `unfold` of a null constant (`unsupported_statement`: item 6 admits the null constant for `fold` only)
// Pre-registered from record 0070 items 2, 4 and 6, before any run; six rejections, one per function (invariant 2). UNSURE: the tag of the `unfold` of a null constant (the record names none; the encoder's `unsupported_statement` as for the other `fold`/`unfold` argument forms) and of the `fold` over a global
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool stack(struct stack *s)
{
  return cerastes_owns_block(s) && nodes(s->head);
}

struct node *g;

void over_a_global(void)
    CERASTES_REQUIRES(nodes(g))  // <- here
{
}

void over_a_load(struct stack *s)
    CERASTES_REQUIRES(stack(s) && nodes(s->head))  // <- here
{
  (void)s;
}

void over_an_offset(struct node *n)
    CERASTES_REQUIRES(nodes(n + 1))  // <- here
{
  (void)n;
}

void fold_over_a_load(struct stack *s)
    CERASTES_REQUIRES(stack(s))
{
  CERASTES_UNFOLD(stack(s));
  CERASTES_FOLD(nodes(s->head));  // <- here
}

void fold_over_a_global(void)
{
  CERASTES_FOLD(nodes(g));  // <- here
}

void unfold_a_null_constant(void)
{
  CERASTES_FOLD(nodes(NULL));
  CERASTES_UNFOLD(nodes(NULL));  // <- here
}
