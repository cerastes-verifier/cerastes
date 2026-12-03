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
void f(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
{
  struct P v[3] = {{0, 0}, {0, 0}, {0, 0}};
  sink(&v[1]);
  sink(v + 2);
  sink(v + 3);
  sink(&v[3]);
  sink(&v[i]);
  sink(v + i);
  struct P *q = v + 3;
  sink(q - 1);
  sink(q - i);
  q--;
  sink(q);
}
