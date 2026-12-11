// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 3 and 8 (`!=` of sequence expressions in a predicate's value clause, the form built: a getter of the nested instance against `cerastes_seq_empty(T)`): `ne(n)`'s clause `ne_values(n->next) != cerastes_seq_empty(int)` holds only of the empty list (every tail of a node ends in NULL); `ne_cons` under the same fact in its `requires` (the `fold` row; vacuous to call), `main` builds and disposes the empty list. A `!=` against `cerastes_seq_of(int, c)` is refused by the reader (unsupported_expression, found in the first run's front-end pass): see pred_seq_reject_clause_unequal_of.c
// Pre-registered from record 0074 (Part B), before any run: verifies in both modes (twin: negative/pred_seq_clause_unequal_violated.c); rewritten before any run (test-mutator report 4) from the first draft, whose clause `!= cerastes_seq_of(int, 0)` is refused, and without a getter in a `check`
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
    CERASTES_REQUIRES(ne(rest) && ne_values(rest) != cerastes_seq_empty(int))
    CERASTES_ENSURES(r, ne(r) && r != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(ne(n));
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
