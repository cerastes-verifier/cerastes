#include <cerastes.h>
typedef int F(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r > 0);
typedef struct S { int (*f)(int); } T;
typedef struct S { F *f; } T;
int use(T *t) CERASTES_REQUIRES(cerastes_owns(t->f)) CERASTES_ENSURES(1)
{
    return 0;
}
