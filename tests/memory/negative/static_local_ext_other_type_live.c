// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_live_no_output.c
// Pins: record 0076 item 19: a `live` output of another type refuses the handed-out local (a `live` result is an output like an `owns` one)
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

long* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_live(r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;  // <- here
  return &n;
}

int use(void)
{
  long* p = get();
  int* q = where();
  *q = 1;
  return p == NULL;
}
