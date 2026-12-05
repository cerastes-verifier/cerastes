// expect: rejected cerastes-unsupported_statement @ L68
// expect: rejected cerastes-unsupported_statement @ L79
// expect: rejected cerastes-unsupported_statement @ L80
// expect: rejected cerastes-unsupported_statement @ L86
// expect: rejected cerastes-unsupported_statement @ L97
// mode: c23, c++20
// twin: tests/memory/pred_fold_unfold_local.c
// Pins: 0069 item 6 (home M8 for a marked or `owning` pointer, M4.5f2 for the rest: "the argument is a pointer variable whose address is not taken and that is not marked"); audit A should-fix 2 (`fold_statement`); a `must_init` variable is not used here because it draws a second refusal at the declaration; first-run correction (question 160): the `unfold` of the same cast form after the `fold` through a cast is refused too (a second `unsupported_statement`, correct: the same rule)
// Pre-registered from record 0069 item 6 and audit A should-fix 2, before any run; item 6's argument rule, one refusal per form (invariant 2): `unfold` of a non-variable, `fold` through a cast, `unfold` of an `owning` parameter, `fold` of a variable whose address is taken: `unsupported_statement` at the statement (UNSURE: the record names no tag for these; the encoder prints `unsupported_statement`, as for the loop rule)
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

CERASTES_PREDICATE bool icell(int *p)
{
  return cerastes_owns_block(p);
}

struct cell *create_cell(void)
    CERASTES_ENSURES(r, cell(r))
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(cell(c));
  return c;
}

void cell_set(struct cell *c, int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  c->x = v;
  CERASTES_FOLD(cell(c));
}

int cell_get(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  int v = c->x;
  CERASTES_FOLD(cell(c));
  return v;
}

void cell_dispose(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c));
  free(c);
}

void non_variable(struct cell *c)
    CERASTES_REQUIRES(cell(c))
{
  CERASTES_UNFOLD(cell(c + 0));  // <- here
  free(c);
}

void through_a_cast(void)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  CERASTES_FOLD(icell((int *)c));  // <- here
  CERASTES_UNFOLD(icell((int *)c));  // <- here
  free(c);
}

void owning_parameter(struct cell *c CERASTES_OWNING)
{
  CERASTES_UNFOLD(cell(c));  // <- here
}

void address_taken(void)
{
  struct cell *c = (struct cell *)malloc(sizeof(struct cell));
  if (c == NULL) {
    abort();
  }
  c->x = 0;
  struct cell **pc = &c;
  CERASTES_FOLD(cell(c));  // <- here
  if (pc == NULL) { abort(); }
}
