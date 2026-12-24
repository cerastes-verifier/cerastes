#include <cerastes.h>
#include <stddef.h>
struct wrap { int *p; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct wrap where(void)
{
    static int s[2];
    int *g = get();
    s[0] = 3;
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
    struct wrap w;
    w.p = s;
    return w;
}
