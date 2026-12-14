// expect: rejected cerastes-ghost @ L19
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a call of a `[[noreturn]]` function in a lemma (Audit F: a `_Noreturn` call in ghost code would end a path the erased program does not end)
// Pre-registered from record 0074 (Part L), before any run: one rejection `cerastes-ghost` at the marked line (a call of a `[[noreturn]]` function in a lemma (Audit F: a `_Noreturn` call in ghost code would end a path the erased program does not end)). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

[[noreturn]] void stop(void)
{
  abort();
}

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  stop();  // <- here
})

int keep(int x)
{
  return x;
}
