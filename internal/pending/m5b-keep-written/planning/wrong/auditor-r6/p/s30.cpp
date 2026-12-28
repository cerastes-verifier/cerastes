#include <string>
#include <cerastes.h>
#include <time.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(struct timespec);
}
int main() { return f(1); }
