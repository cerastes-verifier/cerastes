// expect: rejected cerastes-call_in_annotation @ L27
// expect: rejected cerastes-call_in_annotation @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn_unread.c
// Pins: record 0076 item 24: in an unread body a designator that is not the operand itself (a comma) is refused, on its own line beside the refusal of the call
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

void steal(void)
{
}

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && h->cb == (steal(),  // <- here
      inc);  // <- here
}
