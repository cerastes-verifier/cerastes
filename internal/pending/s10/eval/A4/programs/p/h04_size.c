#include <cerastes.h>
#include <stdlib.h>
#include <stddef.h>

struct small { int a; };
struct big { int a; int b[7]; };

int f1(void)
{
  long *p = (long *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 7;
  free(p);
  return 0;
}

int f2(void)
{
  struct big *p = (struct big *)malloc(sizeof(struct small));
  if (p == NULL) {
    return -1;
  }
  p->b[6] = 7;
  free(p);
  return 0;
}

int f3(void)
{
  struct big *p = (struct big *)malloc(sizeof(p));
  if (p == NULL) {
    return -1;
  }
  p->b[6] = 7;
  free(p);
  return 0;
}

int f4(void)
{
  struct big *p = (struct big *)malloc(sizeof(*p) - 4);
  if (p == NULL) {
    return -1;
  }
  p->b[6] = 7;
  free(p);
  return 0;
}

int main(void)
{
  return f1() + f2() + f3() + f4();
}
