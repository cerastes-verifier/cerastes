// expect: rejected cerastes-unsupported_declaration @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_tagless_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8), question 736: the handed-out `s` has a member of a structure without a tag that corresponds to the declared-only function's `B`, so its result may be `&where()->in`
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; } A;
typedef struct { int v; } B;
typedef struct { int k; A in; } O;

B* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

O* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static O s;  // <- here
  return &s;
}

int use(void)
{
  B* a = get();
  a->v = 1;
  O* q = where();
  q->in.v = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
