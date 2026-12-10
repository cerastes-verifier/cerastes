// expect: rejected cerastes-sequence @ L20
// expect: rejected cerastes-sequence @ L26
// expect: rejected cerastes-sequence @ L32
// expect: rejected cerastes-sequence @ L38
// expect: rejected cerastes-sequence @ L44
// expect: rejected cerastes-sequence @ L50
// mode: c23, c++20
// twin: tests/annotations/seq_empty.c
// Pins: 0074 item 1 (home M8; bool and enumerations have no consumer, owner decision of 2026-12-10): a sequence whose elements are not integers (a pointer, a double, a structure, a sequence), or are `bool` or an enumeration
// Pre-registered from record 0074 (Part A), before any run: six rejections `sequence`, one per `pure` function (the line is the function's; question-160 candidate); the functions carry a `requires` so that they are read
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
};

enum color { RED, GREEN };

CERASTES_PURE int pointer_elements(cerastes_seq(int *) s, int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  return k;
}

CERASTES_PURE int double_elements(cerastes_seq(double) s, int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  return k;
}

CERASTES_PURE int struct_elements(cerastes_seq(struct P) s, int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  return k;
}

CERASTES_PURE int nested_elements(cerastes_seq(cerastes_seq(int)) s, int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  return k;
}

CERASTES_PURE int bool_elements(cerastes_seq(bool) s, int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  return k;
}

CERASTES_PURE int enum_elements(cerastes_seq(enum color) s, int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  return k;
}
