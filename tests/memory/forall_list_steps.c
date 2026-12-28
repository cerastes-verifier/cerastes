// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0061 item 9 and 0069/0070's written steps together (owed by S18's session 2, Audit J2-1): a written unfold and fold of a list node before a loop, behind it and behind a `check`, with a quantifier over a parameter's range of structures in the loop's invariant and in the `check`; the lists are locals, the second one's link is written only where `have`
// Pre-registered from the probe m1.c of S18's Audit J2 (internal/pending/m4.5e3/s3/s18-join-probes): verifies
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

// two local lists: o a node of its own, folded; n a node whose link is written only where `have` (then a fresh node c is moved into it)
#define MAKE \
  struct node *o = (struct node *)malloc(sizeof(struct node)); if (o == NULL) { abort(); } \
  o->next = NULL; o->value = 1; CERASTES_FOLD(cerastes_owns_block(o)); \
  struct node *n = (struct node *)malloc(sizeof(struct node)); if (n == NULL) { abort(); } \
  n->value = 1; \
  if (have) { struct node *c = (struct node *)malloc(sizeof(struct node)); if (c == NULL) { abort(); } \
    c->next = NULL; c->value = 5; n->next = c; }
#define STEP CERASTES_UNFOLD(cerastes_owns_block(o)); o->value = 3; CERASTES_FOLD(cerastes_owns_block(o))
#define DROP \
  if (have) { free(n->next); } free(n); free(o)

int before(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m) && cerastes_forall(x_zero, p, m))
{
  MAKE;
  int v = have && n->next->value > 0;
  STEP;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i].x = 0;
    i = i + 1;
  }
  v = have && n->next->value > 0;
  STEP;
  CERASTES_CHECK(cerastes_forall(x_zero, p, m) && (!have || n->next->value <= 2147483647));
  STEP;
  DROP;
  return v;
}
