// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_struct_result_not_handed_out.c
// Pins: record 0076 item 19: an output on a member of a returned structure, of another type than the handed-out local, refuses it
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct pair
{
  long* p;
  int tag;
};

struct pair get_pair(void)
    CERASTES_ENSURES(r, r.p != NULL && cerastes_owns(*r.p));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;  // <- here
  return &n;
}

int use(void)
{
  struct pair a = get_pair();
  *a.p = 1;
  int* q = where();
  *q = 2;
  return 0;
}
