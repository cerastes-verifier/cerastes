// H06: a function called through a pointer returns the address of its own local
#include <cerastes.h>
#include <stddef.h>
int *bad(void)
{
  int x = 1;
  int *q = &x;
  return q;
}
int main(void)
{
  int *(*f)(void) = bad;
  int *r = f();
  return r != NULL;
}
