#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  const char* s = R"(abc)"; char t[] = R"x(a"b)x"; return s[0] + t[0];
}
int main() { return f(1); }
