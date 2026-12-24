// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_static_cover_fact_type.c
// Pins: record 0076 item 19: a call through a pointer of a contract type with no implementer: the method `fnptr_ext_<k>` for the type has the output `int*` and carries the atom of the handed-out `long` local of `where` (an escaped function), so the local is refused
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int* slot_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

long* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static long n;  // <- here
  return &n;
}

int use(slot_fn* f)
    CERASTES_REQUIRES(f != NULL)
{
  int* p = f();
  *p = 1;
  return 0;
}
