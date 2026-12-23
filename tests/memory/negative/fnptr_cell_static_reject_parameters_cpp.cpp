// expect: rejected cerastes-unsupported_declaration @ L17
// twin: tests/memory/fnptr_cell_static_other_type_cpp.cpp
// Pins: record 0076 item 8 (C), question 743 (c): in C++ too, two function types with one result type are one type to a C file behind an `extern "C"` declaration, whatever their parameter lists
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int nullary(void);
typedef int unop(int x);

extern "C" nullary **lookup(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));

unop **where(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r))
{
  static int (*s)(int);  // <- here
  return &s;
}

bool use(void)
{
  int (**p)(void) = lookup();
  return *p != nullptr;
}
