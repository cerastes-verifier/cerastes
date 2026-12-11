// expect: rejected cerastes-annotation_side_effect @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15 (owed by Part G, Audit F; C++): `throw` in a ghost expression
// Pre-registered from record 0074 (Part G), before any run: one rejection at the marked line, tag `ghost` (UNSURE: `annotation_side_effect` or `unsupported_annotation_expression`); the first run may correct an expect line by hand (question 160) with the reason written in this header | CORRECTED after the first run on g1 (question 160): the existing annotation reader owns the form: a throw expression is `annotation_side_effect` ("a throw expression is not allowed in an annotation"), one of the two alternatives the pre-registration named as UNSURE
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  CERASTES_GHOST(int g = x > 0 ? x : throw 1);  // <- here
  return x;
}
