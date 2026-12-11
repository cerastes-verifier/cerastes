// expect: rejected cerastes-ghost @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 13 (b) and 18 (Audit E, SF2: auditor-report-1.md, probes audit-e/u02_ifconstexpr.cpp, k04_decltype.cpp): ghost code inside a statement expression in a `decltype` (C++; an unevaluated context)
// Pre-registered from record 0074 (Part G), before any run and Audit E: 1 rejection `ghost` at the marked line (EDG accepts the ghost local where item 13 (b) does not allow it; the sweep refuses it today with the text that names Part G, and Part G must refuse it with `ghost`); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  decltype(({ CERASTES_GHOST(int q = 0); 3; })) d = 0;  // <- here
  return x + d;
}
