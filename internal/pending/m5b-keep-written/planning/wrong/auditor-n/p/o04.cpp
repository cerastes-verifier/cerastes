#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  const char* s = "hello"; char b[6] = "hello"; char e = '\0'; return s[0] == b[0] && b[5] == e ? 1 : 0;
}
int main() { return f(1) == 1 ? 0 : 1; }
