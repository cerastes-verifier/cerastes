// expect: rejected cerastes-unsupported_declaration @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_other_type.c
// Pins: record 0076 item 8 (C) (M8), question 736: note of question 736: a C17 file's `int (*)()` is compatible with a prototype, so `(void)` here and `(int)` are one type through it (UNSURE: whether the rule reads this far; the alternative is the positive twin, which it is not)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int nullary(void);
typedef int unop(int x);

nullary **lookup(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

unop **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int (*s)(int);  // <- here
  return &s;
}

int use(void)
{
  int (**p)(void) = lookup();
  return *p != NULL;
}
