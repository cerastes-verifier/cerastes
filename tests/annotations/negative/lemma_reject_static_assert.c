// expect: rejected cerastes-ghost @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a `static_assert` in a lemma's body (the edg-backend's B1 and the block-scope sweep, its section 1 row 8: not exempt, reported once at its line)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a `static_assert` in a lemma's body (the edg-backend's B1 and the block-scope sweep, its section 1 row 8: not exempt, reported once at its line)). UNSURE: whether the block-scope `static_assert` sweep reports it as its own tag (`unsupported_statement`/`static_assert`) rather than `cerastes-ghost`; one line either way. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
{
  static_assert(1 == 1, "x");  // <- here
})

int keep(int x)
{
  return x;
}
