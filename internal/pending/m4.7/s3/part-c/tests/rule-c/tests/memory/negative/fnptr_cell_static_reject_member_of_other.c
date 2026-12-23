// expect: rejected cerastes-unsupported_declaration @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_other_type.c
// Pins: record 0076 item 8 (C) (M8), question 736: a member of the handed-out structure has the type of the output's pointee under the rule: `&where()->cb` may be the answer of `lookup`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int second_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

second_fn **lookup(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

struct holder {
  int k;
  first_fn *cb;
};

struct holder *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct holder s;  // <- here
  return &s;
}

int use(void)
{
  second_fn ** p = lookup();
  return *p != NULL;
}
