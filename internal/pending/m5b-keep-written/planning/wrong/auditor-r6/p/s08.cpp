#include <string>
#include <cerastes.h>
struct A { std::string s; int a; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)__builtin_offsetof(A, a);
}
int main() { return f(1); }
