// expect: rejected undefined_identifier @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: a lemma that calls a lemma defined after it, in C++ (EDG: the identifier is undefined at the call; there is no mutual recursion among lemmas)
// Pre-registered from record 0074 (Part L), before any run: one rejection `undefined_identifier` at the marked line (a lemma that calls a lemma defined after it, in C++ (EDG: the identifier is undefined at the call; there is no mutual recursion among lemmas)). UNSURE: the EDG tag `undefined_identifier` at the call (the edg-backend's probe s01 for C++). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void a(int x)
    CERASTES_REQUIRES(0 <= x)
{
  b(x);  // <- here
})

CERASTES_LEMMA(void b(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

int keep(int x)
{
  return x;
}
