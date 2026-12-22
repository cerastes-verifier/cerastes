// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_permissions.c
// Pins: record 0076 items 1 and Not built (0069 item 4): a predicate instance in a contract type's contract, refused as on a function without a body
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool is_cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

typedef void visit_fn(struct cell *c)
    CERASTES_REQUIRES(is_cell(c));  // <- here

void visit(visit_fn *f, struct cell *c)
    CERASTES_REQUIRES(f != NULL && is_cell(c))
{
  f(c);
}
