// expect: rejected cerastes-unsupported_declaration @ L19
// mode: c23, c++20
// twin: tests/memory/static_local_ext_tagless_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8), question 736: the test recurses into a member that is a structure: the two inner structures, each without a tag, correspond
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; } I;
typedef struct { int v; } J;
typedef struct { I in; } A;
typedef struct { J in; } B;

B* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

A* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static A s;  // <- here
  return &s;
}

int use(void)
{
  B* a = get();
  a->in.v = 1;
  A* q = where();
  q->in.v = 0;
  CERASTES_CHECK(a->in.v == 1);
  return 0;
}
