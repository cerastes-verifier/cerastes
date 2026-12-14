// expect: rejected spec_only_name_in_code @ L17
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 14 (iv) and 16: a lemma called as a plain statement in code (without `CERASTES_GHOST`): item 14 (iv), the lemma's name is spec-only, EDG refuses its use outside ghost code (the same error Part G's `ghost_reject_use_*` pins show)
// Pre-registered from record 0074 (Part L), before any run: one rejection `spec_only_name_in_code` at the marked line (a lemma called as a plain statement in code (without `CERASTES_GHOST`): item 14 (iv), the lemma's name is spec-only, EDG refuses its use outside ghost code (the same error Part G's `ghost_reject_use_*` pins show)). UNSURE: none of substance (the EDG tag is the fork's `spec_only_name_in_code`); not native-ok: the erased program has no `lem`. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void lem(int x)
    CERASTES_REQUIRES(0 <= x)
{
})

int plain(int x)
    CERASTES_REQUIRES(0 <= x)
{
  lem(x);  // <- here
  return x;
}
