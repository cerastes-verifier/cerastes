// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 4 (E20, E3): two results of a function without a body, then a lend of one; two made and two destroyed; a pointer given a second result; one given back beside a global the caller holds
// Pre-registered from record 0086 (S19 Part A), before its code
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

int n;
int *get_beside(void)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_ENSURES(cerastes_owns(n))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void put_beside(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(n))
    CERASTES_ENSURES(cerastes_owns(n));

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

void beside_a_global(void)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_ENSURES(cerastes_owns(n))
{
  (void)"x"[0];
  int *p = get_beside();
  *p = 3;
  put_beside(p);
}
