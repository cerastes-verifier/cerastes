#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  char c = 'a'; int i = 'b'; char z = '\0'; char n = '\n'; char x = '\x41'; char o = '\101'; return c + i + z + n + x + o;
}
int main() { return f(1); }
