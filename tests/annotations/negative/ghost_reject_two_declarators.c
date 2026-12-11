// expect: rejected spec_only_bad_form @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 13 (b): `G` is a declaration of ONE variable (two declarators in one ghost statement)
// Pre-registered from record 0074 (Part G), before any run: one rejection `cerastes-ghost` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header | CORRECTED after the first run on g1 (question 160): EDG's own error #3617 `spec_only_bad_form` ("spec-only code must be a declaration of variables, an expression or a function definition") reports two declarators before the back end
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  CERASTES_GHOST(int a = 0, b = 1);  // <- here
  return x;
}
