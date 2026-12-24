// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4 (question 1020), what the header adds besides a group is taken away too: `cerastes_unfolding` in a getter through a wrapper of the program, the `;` of `CERASTES_LEMMA` behind its anchor, a ghost call. The twin: negative/two_readings_unfolding_counted.c
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: verifies in both modes (the two readings are the same tokens).
#include <cerastes.h>

struct cell {
  int v;
};

CERASTES_PREDICATE bool boxed(struct cell *c)
{
  return cerastes_owns_block(c);
}

#define READ_BOXED(c, e) cerastes_unfolding(boxed(c), e)

CERASTES_PURE int boxed_value(struct cell *c)
    CERASTES_REQUIRES(boxed(c))
{
  return READ_BOXED(c, c->v);
}

CERASTES_LEMMA(void positive(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(n > 0)
{
})

void set(struct cell *c)
    CERASTES_REQUIRES(boxed(c))
    CERASTES_ENSURES(boxed(c) && boxed_value(c) == 1)
{
  CERASTES_UNFOLD(boxed(c));
  c->v = 1;
  CERASTES_GHOST(positive(1));
  CERASTES_FOLD(boxed(c));
}
