// expect: rejected cerastes-unsupported_declaration @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_tagless_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8), question 736: the handed-out `s` has an array of structures without a tag that correspond to `B`, so the declared-only function may return an element of it, which the cover never lists
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; } A;
typedef struct { int v; } B;
typedef struct { int k; A e[2]; } O;

B* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static O s;  // <- here
  return &s.k;
}

int use(void)
{
  B* a = get();
  a->v = 1;
  int* q = where();
  *q = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
