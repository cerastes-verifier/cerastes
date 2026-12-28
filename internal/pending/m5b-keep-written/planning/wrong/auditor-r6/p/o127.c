#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  char s[4] = "abc"; char t[4] = {0}; char u[] = {'a', 0}; return s[0] + t[0] + u[1];
}
int main(void) { return f(1); }
