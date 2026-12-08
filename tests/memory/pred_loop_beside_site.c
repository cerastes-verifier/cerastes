// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 11 (questions 555 and 561; the Part A briefing's answer 7): a predicate loop over a user's predicate in a function whose `requires` holds a block site over a pointer parameter (an empty closure: it holds nothing but list instances, by the letter); the loop uses no pointer variable but its holder `n`, so the site stays in the frame and `*p` is read after the loop
// Pre-registered from record 0071 item 11, before any run (session 1's draft build/m4.5f4/s1/test-mutator/drafts/partC); verifies in both modes once Part C lands (until then `unsupported_statement` at the loop, record 0070 item 11 as built)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

int tally(int *p, int k)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_block(p) && r == *p)
{
  struct node *n = NULL;
  CERASTES_FOLD(nodes(NULL));
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (n == NULL) {
      i++;
    } else {
      i++;
    }
  }
  CERASTES_UNFOLD(nodes(n));
  return *p;
}
