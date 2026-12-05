// expect: rejected cerastes-unsupported_annotation @ L63
// expect: rejected cerastes-unsupported_annotation @ L64
// mode: c23
// c-only: restrict does not exist in C++20 (EDG, clang++ and g++ refuse it, decision 0037 item 2)
// twin: tests/memory/pred_set_call.c
// Pins: 0069 item 4 (home M8: a pointer marked `restrict` as an instance's argument); audit A should-fix 2 (`predicate_use`); first-run correction (question 160): record 0064 item 19's own refusal of every `restrict` parameter, `unsupported_annotation` at the function head, stands beside the instance refusal at the clause (today's rule, unchanged)
// Pre-registered from record 0069 item 4 and audit A should-fix 2, before any run; an instance in the contract of a function with a `restrict` pointer parameter: `unsupported_annotation` at the clause (C only: `restrict` does not exist in C++)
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

void restrict_parameter(struct cell *restrict c)  // <- here
    CERASTES_REQUIRES(cell(c))  // <- here
{
  (void)c;
}
