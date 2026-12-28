#include <string>
#include <vlibc/cstdlib>
int arm(void) [[cerastes::ensures(r, r == 1)]]
{
#ifdef VLIBC_CSTDLIB
  return 1;
#else
  int a[1] = {0};
  int i = 1;
  return a[i];
#endif
}
int main() { return arm(); }
