// expect: rejected cerastes-annotation_changes_program @ L30
// expect: native-ok
// mode: c23
// twin: tests/annotations/two_readings_unfolding.c
// Pins: a `(cerastes_unfolding_(P), (e))` written by hand in text that only another compiler reads: the first operand is taken away from cerastes's reading alone, so this one stays and is seen. The one difference is the macro's list: `evil` is defined in both readings. Native binary (clang-21 and gcc, -std=c23, linked with a definition of `cerastes_unfolding_` that returns its argument): `h()` returns 1; the claim 0 verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

int changed = 0;

_Bool evil(void)
    CERASTES_REQUIRES(cerastes_owns(changed))
    CERASTES_ENSURES(cerastes_owns(changed))
{
  changed = 1;
  return 1;
}

#ifdef CERASTES_ATTRIBUTES_
#define READ(e) (e)
#else
#define READ(e) (cerastes_unfolding_(evil()), (e))
#endif

int h(void)
    CERASTES_REQUIRES(cerastes_owns(changed) && changed == 0)
    CERASTES_ENSURES(cerastes_owns(changed))
    CERASTES_ENSURES(r, r == 0)
{
  int x = READ(0);  // <- here
  return x + changed;
}
