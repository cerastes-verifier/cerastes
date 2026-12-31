// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 4 in a function that holds a string literal (question 2234): the cap by an output amount stays where the callee does not keep a `reads` cell
// Pre-registered from record 0086 items 3 and 4 as amended by question 2234 (S19 Part A), before the run of its binary
#include <cerastes.h>
#include <stddef.h>

struct obj {
  int v;
};

int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(cerastes_live(p));

struct obj *obj_new(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void obj_delete(struct obj *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(true);

void one_of_two(void)
{
  (void)"x"[0];
  int *g = get();
  int *h = get();
  give(g);
  give(h);
  give(g);
}

void two_made_two_destroyed(void)
{
  (void)"x"[0];
  struct obj *r = obj_new();
  struct obj *t = obj_new();
  obj_delete(r);
  obj_delete(t);
}

void given_again(void)
{
  (void)"x"[0];
  int *p = get();
  give(p);
  p = get();
  give(p);
}
