#include <string>
#include <cerastes.h>
#include <chrono>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(std::chrono::days::rep);
}
int main() { return f(1); }
