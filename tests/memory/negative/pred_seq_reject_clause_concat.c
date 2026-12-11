// expect: rejected cerastes-sequence @ L28
// mode: c23, c++20
// twin: tests/memory/pred_seq_clause_equal.c
// Pins: 0074 item 3 as narrowed (home M8): a `==` against `cerastes_seq_concat(...)` in a predicate's value clause is refused by the reader, tag `sequence`, once, at the predicate's declaration line (as the other S-B4 pins): "the predicate \"nodes\": its value clause compares sequences that are not g(p->m) of a sequence-valued getter or cerastes_seq_empty(T) (an _of, _concat, _at, _take, _drop or ?: in a clause: M8, record 0074 item 3)" (a clause holds `==`/`!=` of a getter on the link against another getter or `_empty` only)
// Pre-registered from the edg-backend's relay (report 3), before any run: one rejection: `sequence` at L28. Corrected before its first run (question 160): the first draft expected `unsupported_expression` at the `return` line (L30), the refusal the front end gave while the reader did not yet name the form; the reader now refuses it with the `sequence` tag at the predicate's line, so the expectation and the `// <- here` marker moved to L28
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct stack {
  struct node *head;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)  // <- here
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && node_values(n->next) == cerastes_seq_concat(node_values(n->next), cerastes_seq_empty(int)));
}

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  (void)n;
}
