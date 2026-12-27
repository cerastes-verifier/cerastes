#include <cerastes.h>
const int t[2][2] = {
  {1, 0},
  {0, 4},
};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return t[0][1] + t[1][1];
}
int main() { return f(1); }
