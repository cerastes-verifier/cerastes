// expect: verified
// mode: c23, c++20
#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
enum e { NEG = -3, POS = 4 };

int names(struct node *n, int have$, int a__3, int null, int write, unsigned long long u, long long l, signed char c, enum e e, bool b, unsigned __int128 w, struct node *cafe)
    CERASTES_REQUIRES(n != NULL && (n == NULL || cerastes_owns_block(n)))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
  v = have$ && n->next->value > 0;
  v = a__3 && n->next->value > 0;
  v = null && n->next->value > 0;
  v = (write || !null) && n->next->value > 0;
  v = u == 18446744073709551615ull && n->next->value > 0;
  v = l > -9223372036854775807ll && n->next->value > 0;
  v = l != (-9223372036854775807ll - 1) && n->next->value > 0;
  v = c == 'a' && n->next->value > 0;
  v = c > -0 && n->next->value > 0;
  v = e == NEG && n->next->value > 0;
  v = e >= POS && n->next->value > 0;
  v = b && n->next->value > 0;
  v = !!b && n->next->value > 0;
  v = b == true && n->next->value > 0;
  v = b == (c != 0) && n->next->value > 0;
  v = (b != 0) == (c != 0) && n->next->value > 0;
  v = w > 3 && n->next->value > 0;
  v = cafe != NULL && n->next->value > 0;
  v = cafe == 0 && n->next->value > 0;
  v = 1 && n->next->value > 0;
  v = true && n->next->value > 0;
  v = NULL == cafe || n->next->value > 0;
  v = have$ ? n->next->value : a__3 ? n->next->next->value : 0;
  v = (have$ && a__3) || (null && n->next->value > 0);
  v = !(have$ && a__3) && n->next->value > 0;
  v = !(have$ < -1) && n->next->value > 0;
  v = have$ > +1 && n->next->value > 0;
  v = have$ > ~0 && n->next->value > 0;
  v = have$ > 1 + 1 && n->next->value > 0;
  v = have$ > (int)sizeof(int) && n->next->value > 0;
  const int k = -5;
  v = k < 0 && n->next->value > 0;
  static const int s = -5;
  v = s < 0 && n->next->value > 0;
  switch (have$ && n->next->value > 0) { case 1: v = 2; break; default: break; }
  return have$ && n->next->value > 0;
}
