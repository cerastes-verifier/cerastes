
#include <cerastes.h>
__attribute__((noreturn)) void ex(int);
int pk(int (*q)(int))
    CERASTES_ENSURES(r, r == 1)
{ return 1; }
int pk(int (*q)(int) noexcept)
    CERASTES_ENSURES(r, r == 2)
{ return 2; }
int foo(int) noexcept(__is_same(decltype(&ex), void(*)(int)));
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  decltype(&foo) q = nullptr; return pk(q);
}
int main() { return f(); }
