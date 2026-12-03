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
struct HP {
  struct P *q;
  int k;
};
void f(void)
{
  struct HP h;
  h.k = 0;
  sink(h.q);
}
