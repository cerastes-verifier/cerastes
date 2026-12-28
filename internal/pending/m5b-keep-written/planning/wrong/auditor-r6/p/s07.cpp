#include <string>
#include <cerastes.h>
#include <cstddef>
struct A { std::string s; int a; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)offsetof(A, a);
}
int main() { return f(1); }
