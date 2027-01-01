#include <cerastes.h>
struct H { int *p; int k; };
struct S { int a; int n; };
struct N { struct S s; int z; };
typedef void set_fn(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(cerastes_owns(*q) && *q == 9);
struct O { set_fn *set; int k; };
#define LOOP CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
int g = 5;
struct S gs = {1, 5};
void set9(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(cerastes_owns(*q) && *q == 9) { *q = 9; }
void setH(struct H *h) CERASTES_REQUIRES(cerastes_owns(*h) && cerastes_owns(*h->p)) CERASTES_ENSURES(cerastes_owns(*h) && cerastes_owns(*h->p) && h->p == cerastes_old(h->p)) { *h->p = 9; }
void setS(struct S *s) CERASTES_REQUIRES(cerastes_owns(*s)) CERASTES_ENSURES(cerastes_owns(*s)) { s->n = 9; }
void setg(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { g = 9; }
int f_callee(void) { int x = 5; int i = 0;
  LOOP while (i < 3) { set9(&x); i = i + 1; }
  return 0; }
int f_callee_h2(void) { int x = 5; struct H h = {&x, 0}; int i = 0;
  LOOP while (i < 3) { set9(h.p); i = i + 1; }
  return 0; }
int f_fnptr(void) { int x = 5; struct O o = {set9, 0}; int i = 0;
  LOOP while (i < 3) { o.set(&x); i = i + 1; }
  return 0; }
int f_fnptr_local(void) { int x = 5; set_fn *s = set9; int i = 0;
  LOOP while (i < 3) { s(&x); i = i + 1; }
  return 0; }
int f_callee_s(void) { struct N n = {{1, 5}, 3}; int i = 0;
  LOOP while (i < 3) { setS(&n.s); i = i + 1; }
  return 0; }
int f_callee_member(void) { struct N n = {{1, 5}, 3}; int i = 0;
  LOOP while (i < 3) { set9(&n.s.n); i = i + 1; }
  return 0; }
int f_global(void) CERASTES_REQUIRES(cerastes_owns(g) && g == 5) CERASTES_ENSURES(cerastes_owns(g)) { int i = 0;
  LOOP while (i < 3) { setg(); i = i + 1; }
  return 0; }
int f_global_cond(void) CERASTES_REQUIRES(cerastes_owns(g) && g == 5) CERASTES_ENSURES(cerastes_owns(g)) { int i = 0;
  LOOP while (i < 3) { i == 1 ? (g = 9) : 0; i = i + 1; }
  return 0; }
int f_global_ptr(void) CERASTES_REQUIRES(cerastes_owns(g) && g == 5) CERASTES_ENSURES(cerastes_owns(g)) { int *p = &g; int i = 0;
  LOOP while (i < 3) { *p = 9; i = i + 1; }
  return 0; }
int f_global_s(void) CERASTES_REQUIRES(cerastes_owns(gs) && gs.n == 5) CERASTES_ENSURES(cerastes_owns(gs)) { int *p = &gs.n; int i = 0;
  LOOP while (i < 3) { *p = 9; i = i + 1; }
  return 0; }
int f_param(int *p, struct S *s) CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*s) && *p == 5 && s->n == 5) CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*s)) { int *q = &s->n; int i = 0;
  LOOP while (i < 3) { *q = 9; i = i + 1; }
  return 0; }
int f_static(void) { int x = 0; static int c = 5; int i = 0; c = 5;
  LOOP while (i < 3) { c ^= 1; i = i + 1; }
  return 0; }
int main(void) { return 0; }
