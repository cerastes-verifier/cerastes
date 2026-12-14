// expect: rejected cerastes-ghost @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma call with a `(void)` cast around it (`CERASTES_GHOST(f(args))` and nothing else: the call is the whole statement; the edg-backend's probe `pr/q13`)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma call with a `(void)` cast around it (`CERASTES_GHOST(f(args))` and nothing else: the call is the whole statement; the edg-backend's probe `pr/q13`)). UNSURE: the tag and the line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

void use([[maybe_unused]] int x)
    CERASTES_REQUIRES(0 <= x)
{
  CERASTES_GHOST((void)lem(x));  // <- here
}
