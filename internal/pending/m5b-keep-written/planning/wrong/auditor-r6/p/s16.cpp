#include <string>
#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  char b[sizeof(std::string)] = {}; return b[0];
}
int main() { return f(1); }
