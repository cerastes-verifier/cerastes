#include <cerastes.h>
#include <stddef.h>
struct wrap { int *p; };
void keep2(struct wrap w)
    CERASTES_REQUIRES(w.p != NULL);
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(void)
{
    static int s[2];
    int *g = get();
    s[0] = 3;
    *g = 5;
    CERASTES_CHECK(s[0] == 3);
    keep2((struct wrap){s});
}
