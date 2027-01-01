#include <cerastes.h>
#include <stddef.h>
typedef int k_t(int x) CERASTES_ENSURES(r, r >= 100);
k_t f1;
int f1(int x) { return 1; }
void f2(int x);
int u1(void)
{
    int v = f1(0);
    CERASTES_CHECK(v >= 100); // BAD 1
    return v;
}
void f2(int x) { }
int main(void)
{
    return u1() - 1;
}
