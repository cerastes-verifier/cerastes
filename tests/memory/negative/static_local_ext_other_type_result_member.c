// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_struct_result_not_handed_out.c
// Pins: record 0076 item 19, table S0: an output on a member of the result's pointee (`owns(r->x)`), of a structure that the handed-out `int` local is not, refuses the local
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct box
{
  long x;
  int tag;
};

struct box* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->x));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;  // <- here
  return &n;
}

int use(void)
{
  struct box* p = get();
  p->x = 1;
  int* q = where();
  *q = 2;
  return 0;
}
