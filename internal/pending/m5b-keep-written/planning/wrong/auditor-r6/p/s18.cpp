#include <string>
#include <cerastes.h>
enum { K = sizeof(std::string) };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return K;
}
int main() { return f(1); }
