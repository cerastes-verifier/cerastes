// expect: rejected cerastes-unsupported_expression @ L73
// expect: rejected cerastes-unsupported_expression @ L81
// expect: rejected cerastes-unsupported_expression @ L87
// expect: rejected cerastes-unsupported_expression @ L95
// expect: rejected cerastes-unsupported_expression @ L105
// expect: rejected cerastes-unsupported_expression @ L113
// expect: rejected cerastes-unsupported_expression @ L121
// expect: rejected cerastes-unsupported_expression @ L128
// expect: rejected cerastes-unsupported_expression @ L137
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M4.5f2; audit A should-fix 2, `instance_call_stands_alone`: an expression argument and a global argument [the argument rule: each argument is a constant or an unmarked variable whose address is not taken], `+=`, a store target, a comma, `?:` [both arms are calls: the first one is refused, UNSURE whether the second adds a line], `return f(c) + 1`, a call as an argument, a call in a condition; `pred_reject_call_in_expression.c` (an operand of `+`) and `pred_reject_call_address_taken_argument.c` already pin two more); the tag is `unsupported_expression` at the call
// Pre-registered from record 0069 item 4 and audit A should-fix 2, before any run; item 4's stand-alone rule, one refusal per form (invariant 2): an expression argument, a global argument, a call as an argument, `+=`, a store through a pointer, a comma, `?:`, a condition, `return f(c) + 1`: `unsupported_expression` at the call (or at the call whose argument is refused), one error per function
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

void expression_argument(int v)
    CERASTES_REQUIRES(v < 100)
{
  struct cell *c = create_cell();
  cell_set(c, v + 1);  // <- here
  cell_dispose(c);
}

struct cell *g;

void global_argument(void)
{
  cell_dispose(g);  // <- here
}

void call_as_argument(void)
{
  struct cell *c = create_cell();
  cell_set(c, cell_get(c));  // <- here
  cell_dispose(c);
}

void compound_assignment(void)
{
  struct cell *c = create_cell();
  int x = 0;
  x += cell_get(c);  // <- here
  if (x < 0) { abort(); }
  cell_dispose(c);
}

void store_target(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  struct cell *c = create_cell();
  *p = cell_get(c);  // <- here
  cell_dispose(c);
}

void comma_operand(void)
{
  struct cell *c = create_cell();
  int x = 0;
  x = (cell_set(c, 1), 3);  // <- here
  if (x < 0) { abort(); }
  cell_dispose(c);
}

void conditional_operator(int k)
{
  struct cell *c = create_cell();
  k ? cell_get(c) : cell_get(c);  // <- here
  cell_dispose(c);
}

void condition(void)
{
  struct cell *c = create_cell();
  if (cell_get(c)) {  // <- here
    abort();
  }
  cell_dispose(c);
}

int return_sum(void)
{
  struct cell *c = create_cell();
  return cell_get(c) + 1;  // <- here
}
