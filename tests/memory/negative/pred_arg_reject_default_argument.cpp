// expect: rejected cerastes-unsupported_expression @ L20
// mode: c++20
// twin: tests/memory/pred_arg_positions.c
// Pins: record 0076 item 20 (Audit A, should-fix 2): a C++ default argument that is no plain constant beside an instance is not read as a pure read: it is refused. The message stands at the default argument, in the callee's declaration, where the refusal stood before item 20, not at the call (corrected after its first run, question 160: the line was predicted at the call)
// Written at session 6 after Part A's code (Audit A): not a pre-registered one
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

int limit = 7;

void keep(struct cell *c, [[maybe_unused]] int v = limit + 1)  // <- here
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
}

void defaulted(struct cell *c)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  keep(c);
}
