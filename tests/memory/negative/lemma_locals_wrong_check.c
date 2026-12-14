// expect: error check @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_locals_three_types.c
// Pins: 0074 item 16 (a lemma body's `check` is verified over its locals): a false claim about the sequence local (`len(t) == 3`) fails at that `check` inside the lemma (one error)
// Pre-registered from record 0074 (Part L), before any run: one error, category `check` at the marked line (the length of the local sequence `t` (`s` has length 1, plus one element) is claimed to be 3). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void locals_of_three_types(int x, int *p, cerastes_seq(int) s)
    CERASTES_REQUIRES(0 <= x && x < 1000 && cerastes_owns(*p) && *p == x && cerastes_seq_len(s) == 1)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == x)
{
  int y = x + 1;
  int *q = p;
  cerastes_seq(int) t = cerastes_seq_concat(s, cerastes_seq_of(int, y));
  if (q != NULL) {
    CERASTES_CHECK(y == x + 1 && cerastes_seq_len(t) == 3 && *q == x);  // <- here
  }
})

int use_locals(void)
    CERASTES_ENSURES(r, r == 5)
{
  int v = 5;
  int *pv = &v;
  CERASTES_GHOST(cerastes_seq(int) one = cerastes_seq_of(int, 7));
  CERASTES_GHOST(locals_of_three_types(5, pv, one));
  return *pv;
}
