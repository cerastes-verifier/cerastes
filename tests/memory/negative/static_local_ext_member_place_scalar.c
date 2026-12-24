// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/static_local_ext_same_type_struct.c
// Pins: record 0076 item 19, "Only the result itself is listed" (question 827): a `static int` beside an `int` member of the result was sound, and is refused with the unsound forms: the list holds only what is shown
// Pre-registered from record 0076 item 19 (question 827) before this program was run; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

struct box
{
  int in;
  int k;
};

struct box* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->in));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s;  // <- here
  return &s;
}

int use(void)
{
  struct box* p = get();
  int* q = where();
  *q = 3;
  p->in = 5;
  CERASTES_CHECK(*q == 3);
  return *q;
}
