#include <string>
#include <chrono>
#include <locale>
#include <regex>

#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  std::messages_base::catalog c = 3000000000; return c == 3000000000 ? 0 : 1;
}
int main() { return f(1); }
