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
struct HI {
  int *r;
  int k;
};
void sinki(int *)
{
  (void)0;
}
void f(void)
{
  struct HI h;
  h.k = 0;
  sinki(h.r);
}
