// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 16 and 18 (parameters of the three types and a local of each): a lemma with an integer, a pointer (owned, handed back) and a sequence parameter, and a local of each type with an initializer (`y`, `q`, `t`, never assigned again); a caller passes a pointer VARIABLE (`pv = &v`), an integer literal and a ghost sequence local as the arguments; the lemma returns the cell it was given (`ensures owns(*p) && *p == x`)
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_locals_wrong_check.c). UNSURE: (a) a pointer local read through (`*q`) in a lemma's `check`; (b) a pointer parameter's `owns` returned by the lemma's `ensures` (no write, the value the same); (c) the integer literal argument `5` and the caller's `v` agree (`*p == x`: `v` is 5 through `pv`); (d) a ghost local passed as the sequence argument. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    CERASTES_CHECK(y == x + 1 && cerastes_seq_len(t) == 2 && *q == x);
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
