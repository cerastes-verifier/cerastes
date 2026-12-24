// expect: rejected cerastes-unsupported_declaration @ L18
// mode: c23, c++20
// twin: tests/memory/static_local_ext_tagless_not_handed_out.c
// Pins: record 0076 item 19, question 738: the wrong program. The other file holds `C2* get(void) { void* p = where(); return p; }` with two structures without a tag, so the result of `get` is `s` itself: the check of `a->v` after the write through `q` is false in the real program, and the typed model took the two for two objects. The local is refused at its declaration
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; int x; } A;
typedef struct { int v; int y; } B;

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
  a->v = 1;
  A* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return a->v;
}
