#include <string>
#include <cerastes.h>
struct A { union { std::string s; int i; }; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(A);
}
int main() { return f(1); }
