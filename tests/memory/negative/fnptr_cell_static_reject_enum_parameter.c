// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_static_other_type.c
// Pins: record 0076 item 8 (C) (M8), question 736: `enum color` and `unsigned` parameters are one C type where the enumeration's compatible type is `unsigned`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

enum color { RED, GREEN };

typedef void take_unsigned(unsigned x);
typedef void take_color(enum color x);

take_unsigned **lookup(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

take_color **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static void (*s)(enum color);  // <- here
  return &s;
}

int use(void)
{
  void (**p)(unsigned) = lookup();
  return *p != NULL;
}
