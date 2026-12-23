// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_other_type.c
// Pins: record 0076 item 8 (C) (M8), question 736: `enum color (*)(void)` and `int (*)(void)` are one C type where the enumeration's compatible type is `int`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

enum color { RED, GREEN };

typedef int nullary(void);
typedef enum color picker(void);

nullary **lookup(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

picker **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static enum color (*s)(void);  // <- here
  return &s;
}

int use(void)
{
  int (**p)(void) = lookup();
  return *p != NULL;
}
