#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int zero(int x) { (void)x; return 0; }
int main(void)
{
  [[cerastes::uninit]] unop t[2];
  t[0] = zero;
  return t[0](1);
}
