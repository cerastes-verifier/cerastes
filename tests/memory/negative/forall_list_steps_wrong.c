// expect: error check @ L60
// expect: error check @ L62
// expect: error invariant-preserved @ L76
// expect: error check @ L93
// expect: error null-dereference @ L93
// expect: error permission @ L93
// expect: error uninitialized @ L93
// expect: error permission @ L103
// mode: c23, c++20
// twin: tests/memory/forall_list_steps.c
// Pins: 0061 item 9, 0010 item 11 (owed by S18's session 2, Audit J2-1): five faults beside the written steps of a list, one per place: `vac` has a wrong claim on each side of `have` (check twice: the steps and the loop leave `v` as it was); `inv_wrong` writes a value the quantified invariant forbids (invariant-preserved); `unflagged` reads a link that is unwritten where `have` is false (uninitialized); `past` names one element more than the range the function holds (permission)
// Pre-registered from the probe w1.c of S18's Audit J2 (five faults, each refused at its line), before the first run here; corrected once after it (question 160): W4's one fault, a read of the unwritten link and a dereference of it, gives four rows at its line (uninitialized, null-dereference, permission, check), not the one row first written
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

int vac(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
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
  if (have) {
    CERASTES_CHECK(v == 0);  // <- W1 (wrong: v is 1)
  } else {
    CERASTES_CHECK(v == 1);  // <- W2 (wrong: v is 0)
  }
  DROP;
  return v;
}

int inv_wrong(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m)
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  int v = have && n->next->value > 0;
  STEP;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(x_zero, p, i))  // <- W3 (not kept: the body writes i)
  CERASTES_DECREASES(m - i)
  while (i < m) {
    p[i].x = i;
    i = i + 1;
  }
  DROP;
  return v;
}

int unflagged(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m && cerastes_forall(x_zero, p, m))
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  CERASTES_CHECK((!have || n->next->value == 5) && cerastes_forall(x_zero, p, m));
  STEP;
  CERASTES_CHECK((have || n->next->value == 5) && cerastes_forall(x_zero, p, m));  // <- W4 (the link is unset where `have` is false)
  DROP;
  return 0;
}

int past(int have, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m && m < 1000 && cerastes_forall(x_zero, p, m))
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  CERASTES_CHECK((!have || n->next->value == 5) && cerastes_forall(x_zero, p, m + 1));  // <- W5 (one element past the range)
  STEP;
  DROP;
  return 0;
}
