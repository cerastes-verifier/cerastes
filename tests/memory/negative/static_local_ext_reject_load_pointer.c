// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_pointer.c
// Pins: record 0076 item 19: `static int* s` has one address and `owns(*r)` of `get` has exactly its type, so the first output is listed; what refuses is the `int` reached through a load (`owns(**r)`)
// Pre-registered from record 0076 item 19 (question 823) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

int** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r != NULL && cerastes_owns(**r));

int** where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int* s;  // <- here
  return &s;
}

int use(void)
{
  int** pp = get();
  **pp = 1;
  int** q = where();
  *q = NULL;
  CERASTES_CHECK(**pp == 1);
  return 0;
}
