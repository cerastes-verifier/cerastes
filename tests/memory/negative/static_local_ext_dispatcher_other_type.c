// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_handed.c
// Pins: record 0076 item 19: a contract type with an implementer: the dispatcher and `fnptr_ext_<k>` have the output `int*` and carry the atom of the handed-out `long` local that the implementer reaches, so the local is refused
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

typedef int* slot_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

static long* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static long n;  // <- here
  return &n;
}

int* slot(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s = 0;
  long* k = where();
  *k = 0;
  return &s;
}

int use_slot(slot_fn* f)
    CERASTES_REQUIRES(f != NULL)
{
  int* p = f();
  *p = 3;
  return 0;
}

int use(void)
{
  return use_slot(slot);
}
