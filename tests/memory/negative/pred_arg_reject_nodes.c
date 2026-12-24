// expect: rejected cerastes-unsupported_expression @ L32
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L46
// expect: rejected cerastes-unsupported_expression @ L53
// mode: c23
// c-only: `_Generic` is no C++
// twin: tests/memory/pred_arg_arithmetic.c
// Pins: record 0076 item 20, table A0: `_Generic`, GNU's `({ ... })`, a compound literal and a `sizeof` of a variable array are no pure reads; one refusal per function, at the argument
// Written at session 6 after Part A's code, the expectation after a probe of the built binary: not a pre-registered one
#include <cerastes.h>
#include <stdlib.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

void take(struct cell *c, [[maybe_unused]] int v)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
}

void generic_selection(struct cell *c, int k)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  take(c, _Generic(k, int: k, default: 0));  // <- here
}

void statement_expression(struct cell *c, int k)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  take(c, ({ k; }));  // <- here
}

void compound_literal(struct cell *c, int k)
    CERASTES_REQUIRES(cell(c))
    CERASTES_ENSURES(cell(c))
{
  take(c, (int){k});  // <- here
}

void variable_array_size(struct cell *c, int k)
    CERASTES_REQUIRES(cell(c) && 0 < k && k < 8)
    CERASTES_ENSURES(cell(c))
{
  take(c, (int)sizeof(char[k]));  // <- here
}
