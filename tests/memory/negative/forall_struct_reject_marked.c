// expect: rejected cerastes-unsupported_annotation @ L22
// expect: rejected cerastes-unsupported_annotation @ L29
// expect: rejected cerastes-unsupported_annotation @ L37
// mode: c23, c++20
// twin: tests/memory/forall_struct_facts.c
// Pins: 0082 item 4 and 0061 item 4 (question 1963, F1a): a marked parameter read through a member under the binder, by the argument's root: a must_init parameter and a ref_to_uninit parameter in a requires, a ref_to_uninit parameter in its ensures (only must_init promises the flags)
// Pre-registered from record 0082 item 4 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_zero(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x == 0;
}

void requires_must_init(struct P *p CERASTES_MUST_INIT, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_forall(x_zero, p, n)) // <- here
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0].x = 0;
}

void requires_ref_to_uninit(struct P *p CERASTES_REF_TO_UNINIT, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && cerastes_forall(x_zero, p, n)) // <- here
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[0].x = 0;
}

void ensures_ref_to_uninit(struct P *p CERASTES_REF_TO_UNINIT)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && cerastes_forall(x_zero, p, 2)) // <- here
{
  p[0].x = 0;
  p[1].x = 0;
}
