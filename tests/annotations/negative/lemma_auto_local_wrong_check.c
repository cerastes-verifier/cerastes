// expect: error check @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_auto_local.c
// Pins: 0074 item 16 (e): the deduced type is read and checked like a written one: a false claim about an `auto` local fails at the `check` inside the lemma (one error)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one error, category `check` at the marked line (the deduced local is claimed to be `x + 2`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void auto_local(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(x < 1001)
{
  auto v = x + 1;
  if (v > 0) {
    CERASTES_CHECK(v == x + 2 && v <= 1000);  // <- here
  }
})

void use_auto([[maybe_unused]] int k)
    CERASTES_REQUIRES(0 <= k && k < 1000)
{
  CERASTES_GHOST(auto_local(k));
}
