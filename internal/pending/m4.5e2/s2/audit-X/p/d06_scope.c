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
void f(void)
{
  struct P *q = NULL;
  {
    struct P s = {0, 0};
    q = &s;
  }
  sink(q);
}
