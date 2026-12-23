// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L30
// expect: rejected cerastes-unsupported_expression @ L37
// mode: c23, c++20
// twin: tests/memory/fnptr_auto.c
// Pins: record 0076 item 3 (C2): an `auto` local deduced from a contract type has that type: it is not stored as the plain type, the plain type is not stored in it, and it is not passed as the plain type
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int take_plain(int (*g)(int))
{
  return g != NULL;
}

int stored(limit_fn *q)
{
  auto p = q;
  int (*g)(int) = p;  // <- here
  return g != NULL;
}

int assigned(limit_fn *q, int (*g)(int))
{
  auto p = q;
  p = g;  // <- here
  return p != NULL;
}

int passed(limit_fn *q)
{
  auto p = q;
  return take_plain(p);  // <- here
}
