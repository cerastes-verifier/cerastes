#include <cerastes.h>
#define STR(x) #x
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  const char* p = STR(abc); return p[0];
}
int main() { return f(1); }
