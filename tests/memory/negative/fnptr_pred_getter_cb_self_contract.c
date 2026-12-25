// expect: error function-type:permission @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_pred_getter_cb.c
// Pins: record 0076 item 24: a getter compares with a function whose own contract applies that getter (pinned as it turns out)
// Pre-registered from record 0076 item 24 before Part Q's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  bool (*cb)(struct node *n);
};

CERASTES_PREDICATE bool cell(struct node *n)
{
  return cerastes_owns_block(n);
}

bool probe(struct node *n);

CERASTES_PURE int is_probe(struct node *n)
    CERASTES_REQUIRES(cell(n))
{
  return cerastes_unfolding(cell(n), n->cb == probe);  // <- here
}

bool probe(struct node *n)
    CERASTES_REQUIRES(cell(n) && is_probe(n))
    CERASTES_ENSURES(r, cell(n))
{
  return true;
}
