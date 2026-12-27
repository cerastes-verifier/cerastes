#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  const char *s = "abc\
def"; char t[] = "ab\
cd"; return s[0] + t[0];
}
int main(void) { return f(1); }
