#include <stddef.h>

struct S {
  int x;
  int y;
};

int f(struct S *p, int i)
{
  return (p + i)->x;
}
