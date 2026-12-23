// expect: rejected cerastes-unsupported_declaration @ L30
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_other_type.c
// Pins: record 0076 item 8 (C) (M8), question 736: two structures without a tag whose function-pointer members differ only in contract type are one type to another file
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int first_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int second_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef struct {
  first_fn *cb;
} mine;

typedef struct {
  second_fn *cb;
} theirs;

theirs *fetch(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

mine *hold(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static mine s;  // <- here
  return &s;
}

int use(void)
{
  theirs *p = fetch();
  return p->cb != NULL;
}
