#include <string>
#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 7)
{
  char a[32] = {}; a[sizeof(std::string&)] = 7; return a[24];
}
int main() { return f(1); }
