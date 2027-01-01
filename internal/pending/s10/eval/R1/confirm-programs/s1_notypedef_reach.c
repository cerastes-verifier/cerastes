#include <cerastes.h>
typedef int fn(int);
_Noreturn fn g;
int g(int x) { return x; }
int main(void)
{
    int r = g(3);
    CERASTES_CHECK(r >= -2147483647 - 1);
    return 0;
}
