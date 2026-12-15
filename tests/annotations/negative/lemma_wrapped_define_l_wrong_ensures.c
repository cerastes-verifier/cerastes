// expect: error postcondition @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_wrapped_define_l.c
// Pins: the twin of `lemma_wrapped_define_l.c`: the lemma ensures `n < 999` under `requires n < 1000`, which does not follow: one error, `postcondition`, at the lemma's closing line (the closing brace is written in the program's text, inside the macro's argument).
// Pre-registered from record 0074 item 13 ("Superseded in session 5": the owner's answer to the handoff's question 1, 2026-12-15, option (a)) and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (rule R10), before any run (the frozen build `frozen/a` does not exist yet): one error `postcondition` at the marked line, the closing `})` of the lemma (as `lemma_calls_earlier_no_second_call.c`). UNSURE: the line when the lemma's tokens pass through a wrapper macro (the position map takes the closing brace's own position, as for a direct `CERASTES_LEMMA`, in the edg-backend's probe t5.c; a first-run correction of the line, with the reason written here, question 160).
#include <cerastes.h>

#define L(...) CERASTES_LEMMA(__VA_ARGS__)

L(void lem(int n)
    CERASTES_REQUIRES(0 <= n && n < 1000)
    CERASTES_ENSURES(n < 999)
{
})  // <- here

int use(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r == x + 1)
{
  CERASTES_GHOST(lem(x));
  CERASTES_CHECK(x < 1001);
  return x + 1;
}
