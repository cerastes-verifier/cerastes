// expect: rejected cerastes-unsupported_annotation @ L63
// expect: rejected cerastes-unsupported_annotation @ L69
// mode: c23, c++20
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M8: a pointer marked `must_init` or `not_invalidating` as an instance's argument); audit A should-fix 2 (`predicate_use`)
// Pre-registered from record 0069 item 4 and audit A should-fix 2, before any run; an instance in the contract of a function with a `must_init` or a `not_invalidating` pointer parameter: `unsupported_annotation` at the clause (the `owning`, `ref_to_uninit` forms are pred_reject_instance_owning_*.c and pred_reject_instance_ref_to_uninit.c; `restrict` is pred_reject_instance_restrict.c)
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

void must_init_parameter(struct cell *c CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cell(c))  // <- here
{
  (void)c;
}

void not_invalidating_parameter(struct cell *c CERASTES_NOT_INVALIDATING)
    CERASTES_REQUIRES(cell(c))  // <- here
{
  (void)c;
}
