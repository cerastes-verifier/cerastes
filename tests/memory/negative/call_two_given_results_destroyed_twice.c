// expect: error permission @ L46
// mode: c23, c++20
// twin: tests/memory/call_two_given_results.c
// Pins: one result destroyed twice: the capped amount must still be refused at the second call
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
  int *g = get();
  int *h = get();
  give(g);
  give(h);
  give(g);
}

void two_made_two_destroyed(void)
{
  struct obj *r = obj_new();
  struct obj *t = obj_new();
  obj_delete(r);
  obj_delete(r); // the same result again
}

void given_again(void)
{
  int *p = get();
  give(p);
  p = get();
  give(p);
}

void beside_a_global(void)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_ENSURES(cerastes_owns(n))
{
  int *p = get_beside();
  *p = 3;
  put_beside(p);
}
