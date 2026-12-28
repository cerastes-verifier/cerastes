#include <cerastes.h>
static const int t[] = {1, 0, 3, 0}; static const char* const names[] = {"a", "b", 0};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return t[1];
}
int main(void) { return f(1); }
