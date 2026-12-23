#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  int x = 0;
  [[cerastes::uninit]] int *t[2];
  t[0] = &x;
  return *t[0];
}
