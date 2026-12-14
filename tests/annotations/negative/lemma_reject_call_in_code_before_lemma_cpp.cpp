// expect: rejected undefined_identifier @ L11
// mode: c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (b): a real call of a lemma's name in code before the lemma's definition, in C++ (EDG: the identifier is undefined at the call, no implicit declaration)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `undefined_identifier` at the marked line (a real call of a lemma's name in code before the lemma's definition, in C++ (EDG: the identifier is undefined at the call, no implicit declaration)). UNSURE: the EDG tag `undefined_identifier` at the call (as the edg-backend's probe s01 for C++ and `lemma_reject_call_later_lemma_cpp.cpp`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

void use(int x)
{
  lem(x);  // <- here
}

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

int keep(int x)
{
  return x;
}
