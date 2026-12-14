// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (e) (`auto` struck from the owed refusals for locals: EDG's IL keeps a deduced local's type as the type it deduced, so `auto v = x + 1;` reads as `int v = x + 1;`; accepted and pinned as accepted): a lemma with an `auto` local read in a `check`, in C23 and C++20
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: verifies in both modes (twins: lemma_auto_local_wrong_check.c). UNSURE: that C23's `auto` (type inference) is accepted by EDG's C23 mode in a spec-only function body; the edg-backend's probes found it accepted in both modes (the `auto` PARAMETER is refused, `lemma_reject_auto_parameter.cpp`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void auto_local(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(x < 1001)
{
  auto v = x + 1;
  if (v > 0) {
    CERASTES_CHECK(v == x + 1 && v <= 1000);
  }
})

void use_auto([[maybe_unused]] int k)
    CERASTES_REQUIRES(0 <= k && k < 1000)
{
  CERASTES_GHOST(auto_local(k));
}
