// expect: error fold @ L50
// mode: c23, c++20
// twin: tests/memory/pred_seq_clause_equal.c
// Pins: 0074 items 3 and 8: `opt_cons` without `opt_values(rest) == empty` in its `requires`: the `fold` cannot prove the clause (the tail may hold a node); one error, `fold` at the `fold`
// Pre-registered from record 0074 (Part B), before any run: one error: `fold` at the `CERASTES_FOLD(opt(n))` line ; revised before any run (test-mutator report 4, from the first run's lessons): a getter may not be applied in a `check` (refused: `unsupported_annotation`, record 0070 item 8), so the content checks of `main` became calls of helpers whose `requires` state the content (a failed content claim is a `precondition` error at the call line, not a `check`); the helpers `check_content_<k>` keep the instance and the value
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

CERASTES_PREDICATE bool opt(struct node *n);

CERASTES_PURE cerastes_seq(int) opt_values(struct node *n)
    CERASTES_REQUIRES(opt(n))
    CERASTES_DECREASES(opt(n))
{
  return cerastes_unfolding(opt(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), opt_values(n->next)));
}

CERASTES_PREDICATE bool opt(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && opt(n->next) && opt_values(n->next) == cerastes_seq_empty(int));
}

struct node *opt_none(void)
    CERASTES_ENSURES(r, opt(r) && r == NULL && opt_values(r) == cerastes_seq_empty(int))
{
  CERASTES_FOLD(opt(NULL));
  return NULL;
}

struct node *opt_cons(struct node *rest, int value)
    CERASTES_REQUIRES(opt(rest))
    CERASTES_ENSURES(r, opt(r) && opt_values(r) == cerastes_seq_of(int, value))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = rest;
  n->value = value;
  CERASTES_FOLD(opt(n));  // <- here
  return n;
}

void opt_dispose(struct node *n)
    CERASTES_REQUIRES(opt(n))
{
  CERASTES_UNFOLD(opt(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    if (next != NULL) {
      abort();
    }
    CERASTES_UNFOLD(opt(next));
  }
}

void check_content_1(struct node *s)
    CERASTES_REQUIRES(opt(s) && opt_values(s) == cerastes_seq_of(int, 5))
    CERASTES_ENSURES(opt(s) && opt_values(s) == cerastes_old_value(opt_values(s)))
{
  (void)s;
}

int main(void)
{
  struct node *e = opt_none();
  struct node *s = opt_cons(e, 5);
  check_content_1(s);
  opt_dispose(s);
  return 0;
}
