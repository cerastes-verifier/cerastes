#include <cerastes.h>
typedef int F(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r > 0);
extern int (*v)(int);
extern F *v;
typedef typeof(v) T;
typedef F *T;
int use(T p) CERASTES_REQUIRES(p != nullptr) CERASTES_ENSURES(1)
{
    return p(-5);
}
