// expect: rejected cerastes-ghost @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: an `if` in a lemma whose condition declares a variable (`if (int y = x)`: the edg-backend's B6; C++ only)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (an `if` in a lemma whose condition declares a variable (`if (int y = x)`: the edg-backend's B6; C++ only)). UNSURE: the line (the `if`'s) and that EDG prints no discretionary warning for the unused `y` that the harness would count (discretionary warnings are ignored). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
  if (int y = x) {  // <- here
  }
})

int keep(int x)
{
  return x;
}
