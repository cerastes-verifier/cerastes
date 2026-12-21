// expect: rejected cerastes-spec_call_in_code @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_conv_sites.c
// Pins: record 0076 item Not built: a designator of a predicate
// Pre-registered from record 0076 (draft of 2026-12-21), before any run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct cell {
  int x;
};

CERASTES_PREDICATE bool cell(struct cell *c)
{
  return cerastes_owns_block(c);
}

int use(void)
{
  bool (*p)(struct cell *) = cell;  // <- here
  return p != NULL;
}
