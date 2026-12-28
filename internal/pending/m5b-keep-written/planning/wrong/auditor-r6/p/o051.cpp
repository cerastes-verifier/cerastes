#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  unsigned u = 5; unsigned long l = 5; long k = 5u; char c = 65; short s = 7; return (int)(u + l) + (int)k + c + s;
}
int main() { return f(1); }
