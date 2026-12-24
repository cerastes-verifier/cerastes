// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/static_local_ext_loaded_not_handed_out.c
// Pins: record 0076 item 19, table S0: an output on a place behind the result (`owns(*r->p)`), of another type than the handed-out local, refuses it
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct holder
{
  long* p;
};

struct holder* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->p) && r->p != NULL && cerastes_owns(*r->p));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;  // <- here
  return &n;
}

int use(void)
{
  struct holder* h = get();
  *h->p = 1;
  int* q = where();
  *q = 2;
  return 0;
}
