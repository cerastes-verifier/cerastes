// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A, S1: `defined(a ## b)` formed by a macro (`#define D(a, b) defined(a ## b)`) on pieces of an UNDEFINED listed name: `defined` makes no invocation record, so route (b), the formed-name pool, is the only catch (a mutant that drops a name from route (b) must fail here)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (c5 is not frozen yet): route (b) at the earliest own place that supplies a piece: the `#if` line (the `#define` line has parameters only). UNSURE if the build reports another line. The test-mutator confirms or corrects it on the next frozen build (question 160).
#include <cerastes.h>
#define D(a, b) defined(a ## b)
#if D(__OPTI, MIZE__)
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
