#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *slot(int *seen)
    CERASTES_REQUIRES(cerastes_owns(*seen))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*seen) && *seen == 3)
{
    static int s;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    *seen = s;
    return &s;
}
[[cerastes::pure]] int *peek(int *seen)
{
    return slot(seen);
}
int use(int *seen)
    CERASTES_REQUIRES(cerastes_owns(*seen))
    CERASTES_ENSURES(r, cerastes_owns(*seen) && *seen == 3)
{
    (void)slot(seen);
    return 0;
}
