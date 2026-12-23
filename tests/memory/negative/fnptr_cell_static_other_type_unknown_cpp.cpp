// expect: error check @ L16
// twin: tests/memory/fnptr_cell_static_other_type_cpp.cpp
// Pins: record 0076 item 3: the value a declared-only function hands out is not known: nothing says it is non-null
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

typedef long wide_fn(int x);

extern "C" wide_fn **lookup(void)
    CERASTES_ENSURES(r, r != nullptr && cerastes_owns(*r));

bool use(void)
{
  wide_fn **p = lookup();
  CERASTES_CHECK(*p != nullptr);  // <- here
  return *p != nullptr;
}
