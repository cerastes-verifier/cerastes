#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  char s[3][4] = {
    "abc",
    "de",
    ""
  }; return s[0][0];
}
int main(void) { return f(1); }
