#include <cerastes.h>
struct S{int a; bool b; char c; long d; int* e;};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  S s{0, false, 0, 0, 0}; S t{1, true, 'x', 5, nullptr}; S u; u = s; return s.a + t.a;
}
int main() { return f(1); }
