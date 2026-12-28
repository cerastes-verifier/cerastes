#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  char s[] = "abc"; char t[8] = "ab"; return s[0] + t[5];
}
int main() { return f(1); }
