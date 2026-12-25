// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0077 item 5: a `return` that stands directly in an outer kept walk, behind an inner walk and before the inner one's place (the outer step stands in the jump's landing, behind the inner give-back)
// The program of the re-read R1 of S14 (which verified it on a build before this test); registered before this test's first run in the tree
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

int f(struct node *t, int k)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 10)
  CERASTES_DECREASES(10 - k)
  while (k < 10) {
    struct node *u = NULL;
    if (t != NULL) {
      u = t->next;
      CERASTES_INVARIANT(u == NULL || cerastes_owns_block(u))
      while (u != NULL) {
        if (u->value == 5) {
          break;
        }
        u = u->next;
      }
    }
    if (u != NULL) {
      return 2;
    }
    if (t != NULL) {
      t = t->next;
    }
    k++;
  }
  return 0;
}
