// expect: rejected cerastes-predicate @ L14
// mode: c23, c++20
// twin: tests/memory/pred_rec_nodes_forms.c
// Pins: 0070 item 1 (home M8): the whole return value parenthesised (`--il_display` shows `is_parenthesized: TRUE` on the outer `eok_lor`, and not without the parentheses); audit A1 note 9: item 1 admits the guard only as `return p == NULL || (B);`: tag `predicate` at the predicate, once
// Pre-registered from record 0070 item 1, before any run; one rejection: `predicate` at the predicate (the line of its declaration, as pred_reject_body_recursive.c); the whole return value parenthesised (`--il_display` shows `is_parenthesized: TRUE` on the outer `eok_lor`, and not without the parentheses); audit A1 note 9: item 1 admits the guard only as `return p == NULL || (B);`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)  // <- here
{
  return (n == NULL || (cerastes_owns_block(n) && nodes(n->next)));
}

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  (void)n;
}
