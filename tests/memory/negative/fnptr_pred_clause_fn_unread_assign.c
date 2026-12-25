// expect: rejected cerastes-call_in_annotation @ L23
// expect: rejected cerastes-call_in_annotation @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_clause_fn_unread.c
// Pins: record 0076 item 24: in an unread body the other operand is a store, not a read: the designator that is compared is refused as the stored one is (each on a line of its own)
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct holder {
  int (*cb)(int);
};

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return cerastes_owns_block(h) && (h->cb = inc)  // <- here
      == inc;  // <- here
}
