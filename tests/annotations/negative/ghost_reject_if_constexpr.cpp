// expect: rejected cerastes-ghost @ L14
// expect: rejected cerastes-ghost @ L19
// expect: native-ok
// mode: c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 13 (b) and 18 (Audit E, SF2: auditor-report-1.md, probes audit-e/u02_ifconstexpr.cpp): ghost code in the discarded branch of an `if constexpr` in a non-template function (C++): the block is a block of the function's body, but it never runs, and EDG accepts it (the fork refuses spec-only code in templates only); both a discarded `then` and a discarded `else`
// Pre-registered from record 0074 (Part G), before any run and Audit E: 2 rejections `ghost` at the marked lines (EDG accepts the ghost local where item 13 (b) does not allow it; the sweep refuses it today with the text that names Part G, and Part G must refuse it with `ghost`); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  if constexpr (false) {
    CERASTES_GHOST(int g = 0);  // <- here
  }
  if constexpr (true) {
    x = x + 0;
  } else {
    CERASTES_GHOST(int h = 0);  // <- here2
  }
  return x;
}
