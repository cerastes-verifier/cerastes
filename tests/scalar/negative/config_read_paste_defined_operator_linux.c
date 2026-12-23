// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A, S1: the same with `linux`, which cerastes defines in the strict modes (`D(li, nux)`): `defined` makes no record, route (b) is the only catch; `platform: linux` (on macOS neither name is defined and the verified branch is the same one the build takes). Depends on the linux/unix decision being open: if the owner takes `linux` and `unix` out of the list this test is re-expected
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (c5 is not frozen yet): route (b) at the earliest piece: the `#if` line. UNSURE (the question of `linux` and `unix` is open). The test-mutator confirms or corrects it on the next frozen build (question 160).
#include <cerastes.h>
#define D(a, b) defined(a ## b)
#if D(li, nux)
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
