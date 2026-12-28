#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
#define PAIR CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));
#define SIG(f) int f(struct node *n, int have, int k) \
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) \
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
SIG(w1)
{
  int v = 0;
  PAIR
  switch (k) {
  case 1:
    v = have && n->next->value > 0;   // WRONG null
    break;
  default:
    break;
  }
  return v;
}
SIG(w2)
{
  int v = 0;
  PAIR
  switch (k) {
  case 1:
    switch ((have = 1) && n->next->value > 0) {   // WRONG null
    case 1:
      v = 1;
    }
  }
  return v;
}
SIG(w3)
{
  int v = 0;
  PAIR
  struct node *m = n->next;
  if (m != NULL) {
    struct node *t = m->next;
    free(m);
    switch (k) {
    case 1:
    case 2:
      switch (have ? n->next->value : 0) {   // WRONG use after free
      case 1:
        have = 0;
        break;
      }
      break;
    default:
      v = have && n->next->value > 0;   // WRONG use after free
    }
    n->next = t;
  }
  return v;
}
SIG(w4)
{
  PAIR
  switch (k) {
  case 3:
    have = 0;
    k = have || n->next->value > 0;   // WRONG null
  }
  return k;
}
SIG(w5)
{
  PAIR
  if (n->next == NULL) {
    return 0;
  }
  switch (k) {
  case 3:
    k = have && n->next->value > 0;
    n->next = NULL;   // WRONG leak at the return
  }
  return k;
}
