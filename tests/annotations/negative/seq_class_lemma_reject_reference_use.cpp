// expect: rejected cerastes-unsupported_type @ L12
// expect: rejected cerastes-ghost @ L17
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_lemma.cpp
// Pins: 0074 items 12 and 16 (Audit X2 round 3, should-fix 1): a lemma parameter of the type `const cerastes::seq<int>&` is refused (a reference is not a type `cerastes verify` supports: `unsupported_type` at the parameter's line), and the call `lem2(t)` of that lemma from another lemma is refused too (`cerastes-ghost`: the class parameter `t` is used in a way this version does not read: not the object of a member or the source of a copy); a class value is passed to a lemma by value
// Pre-registered from record 0074 (Part X) and the audit's a05_ref_arg_lemma.cpp, before any run: two rejections as frozen/x6 prints them, `unsupported_type` at the reference parameter and `cerastes-ghost` at the call's argument. the first run may correct an expect line by hand (question 160) with the reason written in this header. Corrected after the first run (question 160): the first expect line was spelled `unsupported_type`; the harness requires the tag as printed, `cerastes-unsupported_type` (a spelling fix, the same rejection at the same line).
#include <cerastes.h>
#include <stddef.h>

typedef cerastes::seq<int> S;
CERASTES_LEMMA(void lem2(const S& s) CERASTES_REQUIRES(true) { })  // <- a
CERASTES_LEMMA(void lemk(S t, S u)
    CERASTES_REQUIRES(1 <= t.size() && t.size() < 100)
    CERASTES_ENSURES(t.size() < 100)
{
  S w = t; lem2(t);  // <- b
})

int keep(int x)
{
  return x;
}
