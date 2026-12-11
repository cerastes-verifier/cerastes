// expect: error fold @ L50
// mode: c23, c++20
// twin: tests/memory/pred_seq_clause_unequal.c
// Pins: 0074 items 3 and 8: `ne_cons` without `ne_values(rest) != empty` in its `requires`: the `fold` cannot prove the clause (the tail may be empty); one error, `fold` at the `fold`
// Pre-registered from record 0074 (Part B), before any run: one error: `fold` at the `CERASTES_FOLD(ne(n))` line; rewritten before any run (test-mutator report 4) from the first draft, whose clause `!= cerastes_seq_of(int, 0)` is refused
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

CERASTES_PREDICATE bool ne(struct node *n);

CERASTES_PURE cerastes_seq(int) ne_values(struct node *n)
    CERASTES_REQUIRES(ne(n))
    CERASTES_DECREASES(ne(n))
{
  return cerastes_unfolding(ne(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), ne_values(n->next)));
}

CERASTES_PREDICATE bool ne(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && ne(n->next) && ne_values(n->next) != cerastes_seq_empty(int));
}

struct node *ne_none(void)
    CERASTES_ENSURES(r, ne(r) && r == NULL && ne_values(r) == cerastes_seq_empty(int))
{
  CERASTES_FOLD(ne(NULL));
  return NULL;
}

struct node *ne_cons(struct node *rest, int value)
    CERASTES_REQUIRES(ne(rest))
    CERASTES_ENSURES(r, ne(r) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(ne(n));  // <- here
  return n;
}

void ne_dispose(struct node *n)
    CERASTES_REQUIRES(ne(n) && n == NULL)
{
  CERASTES_UNFOLD(ne(n));
  (void)n;
}

int main(void)
{
  struct node *e = ne_none();
  ne_dispose(e);
  return 0;
}
