// expect: rejected cerastes-unsupported_type @ L11
// expect: frontend-warning volatile_func_param_deprecated @ L11
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a `volatile` parameter of a lemma, in C++ (the existing signature reader refuses the type first: `unsupported_type`; EDG warns that a volatile parameter is deprecated)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-unsupported_type` at the marked line (a `volatile` parameter of a lemma, in C++ (the existing signature reader refuses the type first: `unsupported_type`; EDG warns that a volatile parameter is deprecated)). UNSURE: none: the warning and the tag are what frozen/l1 printed. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void vp(volatile int x) { })  // <- here

int keep(int x)
{
  return x;
}
