#include <ctype.h>
#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
#ifdef toupper
  return a[1];
#else
  return a[0];
#endif
}
int main(void) { return f(); }
