#include <string>
#include <cerastes.h>
extern std::string& gs;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)sizeof(gs);
}
int main() { return f(1); }
