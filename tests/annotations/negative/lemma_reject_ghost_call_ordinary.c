// expect: rejected cerastes-ghost @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16: an ordinary function called in a ghost statement (a ghost statement calls a lemma, nothing else: the edg-backend's B7)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (an ordinary function called in a ghost statement (a ghost statement calls a lemma, nothing else: the edg-backend's B7)). UNSURE: the tag (the encoder's B7 "a call ... that is not a call of a lemma"); and that a ghost statement outside a lemma reaches the same rule as one in a lemma's body (`lemma_reject_call_ordinary.c`). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

int helper(int v)
{
  return v;
}

int use(int x)
{
  CERASTES_GHOST(helper(x));  // <- here
  return x;
}
