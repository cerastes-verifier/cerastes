#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(int **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out))
{
    static struct pair s;
    int *g = get();
    s.a = 3;
    *g = 5;
    CERASTES_CHECK(s.a == 3);
    *out = &s.a;
}
