// expect: rejected cerastes-unsupported_annotation @ L72
// expect: rejected cerastes-unsupported_annotation @ L78
// expect: rejected cerastes-unsupported_annotation @ L85
// expect: rejected cerastes-call_in_annotation @ L92
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M4.5f2 for the global, a loaded pointer or an offset: "M4.5f2" in the encoder's text; M8 for a second instance over one pointer, which the liveness line cannot hold twice) and item 1's precedence paragraph (home M4.5f2 for a `decreases`); audit A should-fix 2 (`predicate_use`); UNSURE: the line of the second of two clauses (the second `requires`) and of `cell2`'s instance
// Pre-registered from record 0069 item 4 and audit A should-fix 2, before any run; item 4's refusals of an instance's position, one per function (invariant 2): over a global (not a parameter or the result), two predicates over one pointer, the same instance twice across two clauses (`unsupported_annotation` at the clause), and a predicate named in a `decreases` (`call_in_annotation` at the call, item 1's precedence paragraph)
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

CERASTES_PREDICATE bool cell2(struct cell *c)
{
  return cerastes_owns_block(c);
}

struct cell *g;

void over_a_global(struct cell *c)
    CERASTES_REQUIRES(cell(g))  // <- here
{
  (void)c;
}

void two_predicates_one_pointer(struct cell *c)
    CERASTES_REQUIRES(cell(c) && cell2(c))  // <- here
{
  cell_dispose(c);
}

void twice_across_two_clauses(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_REQUIRES(cell(c))  // <- here
{
  cell_dispose(c);
}

void in_a_decreases(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_DECREASES(cell(c))  // <- here
{
  cell_dispose(c);
}
