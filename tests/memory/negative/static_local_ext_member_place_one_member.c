// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct.c
// Pins: record 0076 item 19, "Only the result itself is listed" (question 827): a structure with one member at a member place was sound, by an argument about the cover's places, and is refused with the unsound forms: the list holds only what is shown
// Pre-registered from record 0076 item 19 (question 827) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct in
{
  int v;
};

struct box
{
  struct in in;
  int k;
};

struct box* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->in));

struct in* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct in s;  // <- here
  return &s;
}

int use(void)
{
  struct box* p = get();
  struct in* q = where();
  q->v = 3;
  p->in.v = 5;
  CERASTES_CHECK(q->v == 3);
  return q->v;
}
