#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  bool b = 0; bool c = 1; bool d = true; bool e{}; return b + c + d + e;
}
int main() { return f(1); }
