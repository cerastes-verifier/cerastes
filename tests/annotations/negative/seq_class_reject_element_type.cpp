// expect: rejected cerastes-sequence @ L14
// expect: rejected cerastes-sequence @ L21
// expect: rejected cerastes-sequence @ L28
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 items 1 and 12 (c) (home M8; no constraint on `T` at class level: these compile, the reader refuses them as it refuses `cerastes_seq(T)` of those): `cerastes::seq<bool>`, `cerastes::seq<int*>` and a sequence of an enumeration
// Pre-registered from record 0074 (Part X), before any run: three rejections `sequence`, one per declaration
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN };

CERASTES_PURE int bool_elements(cerastes::seq<bool> s, int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  (void)s;
  return k;
}

CERASTES_PURE int pointer_elements(cerastes::seq<int*> s, int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  (void)s;
  return k;
}

CERASTES_PURE int enum_elements(cerastes::seq<color> s, int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  (void)s;
  return k;
}
