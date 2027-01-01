// H31: falling out of do { } while (0) with the address of the body's local kept
#include <cerastes.h>
int main(void)
{
  int *p = 0;
  do {
    int x = 1;
    p = &x;
  } while (0);
  return *p - 1;
}
