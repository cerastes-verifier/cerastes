#include <string>
#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef _GLIBCXX_ASSERTIONS
  return 1;
#else
  return 0;
#endif
}
int main() { return f(); }
