#include <string>
#include <cerastes.h>
template<int K> struct A { int v; }; using X = A<sizeof(std::string)>;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return 0;
}
int main() { return f(1); }
