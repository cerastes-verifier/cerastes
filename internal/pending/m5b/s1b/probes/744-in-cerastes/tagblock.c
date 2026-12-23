#include <cerastes.h>
typedef int F(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r > 0);
int use(void) CERASTES_ENSURES(r, r == 0)
{
    struct S { int (*f)(int); };
    struct S { F *f; };
    return 0;
}
