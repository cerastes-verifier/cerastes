#include <string>
#include <cerastes.h>
struct alignas(std::string) A { char c; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(A);
}
int main() { return f(1); }
