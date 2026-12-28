#include <cerastes.h>
#define JOIN(a, b) a##b
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch (n) { case JOIN(1, 0): return 1; } return 0;
}
int main() { return f(1); }
