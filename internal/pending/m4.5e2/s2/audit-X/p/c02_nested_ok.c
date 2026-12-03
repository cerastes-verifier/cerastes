#include <cerastes.h>
#include <stddef.h>
struct P {
  int x;
  int y;
};
void sink(struct P *)
{
  (void)0;
}
struct S {
  int a;
  struct P t;
};
struct A {
  int n;
  struct P e[2];
};
void sinks(struct S *)
{
  (void)0;
}
void sinka(struct A *)
{
  (void)0;
}
void f(void)
{
  struct S s = {1, {2, 3}};
  sink(&s.t);
  sinks(&s);
  struct A a = {0, {{1, 2}, {3, 4}}};
  sinka(&a);
  sink(&a.e[0]);
  sink(&a.e[1]);
  sink(&a.e[2]);
  sink(a.e);
}
void g(struct S *q, struct A *r, int i)
    CERASTES_REQUIRES(cerastes_owns(*q) && cerastes_owns(*r) && 0 <= i && i < 2)
    CERASTES_ENSURES(cerastes_owns(*q) && cerastes_owns(*r))
{
  sink(&q->t);
  sinks(q);
  sinka(r);
  sink(&r->e[i]);
}
