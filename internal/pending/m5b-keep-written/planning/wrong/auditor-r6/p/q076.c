#include <cerastes.h>
struct S{int a; int b[2];};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  struct S s = (struct S){
    1,
    {0}
  }; return s.a;
}
int main(void) { return f(1); }
