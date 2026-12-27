#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  char s[] = "abc"
    "def"; return s[0];
}
int main() { return f(1); }
