// expect: rejected cerastes-ghost @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (d): a lemma call whose argument has another type than the parameter's (`long` for `int`: each argument an annotation expression of the parameter's EXACT type; EDG converts it silently)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma call whose argument has another type than the parameter's (`long` for `int`: each argument an annotation expression of the parameter's EXACT type; EDG converts it silently)). UNSURE: the tag and message (the edg-backend's B8, "an argument of the lemma call whose type is not the parameter's", the probe `pr/u04`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

void use([[maybe_unused]] long k)
{
  CERASTES_GHOST(lem(k));  // <- here
}
