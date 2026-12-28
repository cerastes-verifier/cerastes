#include <string>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  alignas(std::string) char b[8] = {}; return (int)sizeof(b);
}
int main() { return f(1); }
