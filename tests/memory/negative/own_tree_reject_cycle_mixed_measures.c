// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/own_tree_rec_mutual_dispose.c
// Pins: 0073 item 10 and 'Not built' (home M8): a recursion cycle that mixes an instance measure (`ping`, implied) with an integer one (`pong`, written over `k`): refused naming M8
// Pre-registered from record 0073 item 10 and 'Not built', before any run; one rejection (UNSURE: the tag (`missing_decreases` or `unsupported_annotation`) and the line (a definition's, a `decreases` clause, or a call): the registration guesses the call that closes the cycle; the first run fixes both, the message must name M8) First-run correction (question 160): EDG error #3607 (the `cerastes::decreases` attribute must match on the earlier declaration): the forward declaration now carries the same `decreases`; no expect line changed. Second correction after run 2 (the run reported `unsupported_annotation`, not `missing_decreases`, at the definition of `ping` (line 20): "a recursion cycle through ping whose functions do not all take instance measures or all integer ones (M8, record 0073 item 10)"): the tag and line of the expect line were changed to that, the marker moved to that line.
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

void pong(struct tree *t, int k)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 100)
    CERASTES_DECREASES(k);

void ping(struct tree *t)  // <- here
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    pong(t->left, 3);
    pong(t->right, 3);
    free(t);
  }
}

void pong(struct tree *t, int k)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 100)
    CERASTES_DECREASES(k)
{
  if (k > 0) {
    ping(t);
  } else {
    ping(NULL);
  }
}
