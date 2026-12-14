// expect: rejected cerastes-ghost @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (the locals of a lemma): a local of a lemma with a GNU attribute (`__attribute__((unused))`) is refused (`the local "y" with an attribute`; an attribute can change what the object means, so none is read: Audit L's probes a/a45.c, s/s02.c)
// Pre-registered from Audit L (auditor-report-2.md section 2 item 5 and the fix round's items 2 and 3), before any run: one rejection `cerastes-ghost` at the marked line (the local's declaration). UNSURE: `alignas` is a keyword in C23 and in C++, an alignment specifier the front end keeps as an attribute of the variable (Audit L's s02.c with `_Alignas(16)` printed the same text)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  __attribute__((unused)) int y = x;  // <- here
  CERASTES_CHECK(y == x);
})

int keep(int x)
{
  return x;
}
