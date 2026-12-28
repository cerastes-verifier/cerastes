#include <cerastes.h>
#define CASE(x, y) case x: return y
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch (n) { CASE(1, 2); CASE(3, 4); default: return 0; }
}
int main() { return f(1); }
