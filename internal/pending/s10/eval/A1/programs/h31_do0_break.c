// H31: break out of do { } while (0) with the address of the body's local kept
#include <cerastes.h>
int f(int c)
{
  int *p = 0;
  do {
    int x = 1;
    p = &x;
    if (c != 0) {
      break;
    }
    p = 0;
  } while (0);
  if (p != 0) {
    return *p;
  }
  return 0;
}
int main(void)
{
  return f(1) - 1;
}
