// expect: rejected cerastes-unsupported_declaration @ L17
// mode: c++20
// twin: tests/memory/static_local_ext_tagless_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8), question 736: the rule holds in C++ too: a C file behind `extern "C"` sees one type where this file has two
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; } A;
typedef struct { int v; } B;

extern "C" B* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

extern "C" A* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static A s;  // <- here
  return &s;
}

extern "C" int use(void)
{
  B* a = get();
  a->v = 1;
  A* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return 0;
}
