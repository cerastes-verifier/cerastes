// expect: rejected cerastes-ghost @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a local type definition in a lemma's body (record 0074 item 14 (xii): "a local class in a lemma's body is Part L's")
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a local type definition in a lemma's body (record 0074 item 14 (xii): "a local class in a lemma's body is Part L's")). UNSURE: the reported line is the declaration statement's (its first line, the marker); the tag `cerastes-ghost` (the edg-backend's B1: a `stmk_decl` that declares anything but variables). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  struct pr {  // <- here
    int a;
  };
})

int keep(int x)
{
  return x;
}
