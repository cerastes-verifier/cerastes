// expect: rejected cerastes-unsupported_expression @ L71
// expect: rejected cerastes-unsupported_expression @ L80
// expect: rejected cerastes-unsupported_expression @ L81
// expect: rejected cerastes-unsupported_expression @ L90
// expect: rejected cerastes-unsupported_expression @ L99
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (the stand-alone rule; audit Ar: the encoder admitted these four forms and only the checker stopped them): an assignment to a local declared `extern` in the function (home M4.5f2, item 4's "an automatic local"), an instance-holding call or assignment as an operand of the comma operator, as the `void` arm of `?:`, and under an explicit `(void)` cast (home M8 for the last three); `unsupported_expression` at the call, one error per call (the comma line has two calls, on two lines)
// Pre-registered from record 0069 item 4 and the re-read Ar of audit A's fix batch, before any run; the auditor's probes e_ext.c (an `extern` local target) and e_pos.c (a1 a comma of two assignments, a3 a `void` `?:` arm, a4 a `(void)` cast); UNSURE: the line of each call when written over two lines, and that the second call of the comma is reported too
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

int g;

void extern_target(void)
{
  struct cell *c = create_cell();
  extern int g;
  g = cell_get(c);  // <- here
  cell_dispose(c);
}

void comma_of_assignments(void)
{
  struct cell *c = create_cell();
  int y = 0;
  int z = 0;
  y = cell_get(c),  // <- here
      z = cell_get(c);  // <- here
  if (y < z) { abort(); }
  cell_dispose(c);
}

void void_conditional_arm(int k)
{
  struct cell *c = create_cell();
  int y = 0;
  k ? (void)(y = cell_get(c)) : (void)0;  // <- here
  if (y < 0) { abort(); }
  cell_dispose(c);
}

void explicit_void_cast(void)
{
  struct cell *c = create_cell();
  int y = 0;
  (void)(y = cell_get(c));  // <- here
  if (y < 0) { abort(); }
  cell_dispose(c);
}
