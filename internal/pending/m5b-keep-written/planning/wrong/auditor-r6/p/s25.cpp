#include <string>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  switch (n) { case (int)sizeof(std::string): return 1; default: return 0; }
}
int main() { return f(1); }
