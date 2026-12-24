#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *slot(int *seen, int run)
    CERASTES_REQUIRES(run == 0 || cerastes_owns(*seen))
    CERASTES_ENSURES(r, r != NULL && (run == 0 || (cerastes_owns(*seen) && *seen == 3)))
{
    static int s;
    if (run != 0)
    {
        int *g = get();
        s = 3;
        *g = 5;
        CERASTES_CHECK(s == 3);
        *seen = s;
    }
    return &s;
}
CERASTES_PREDICATE int peek(int **out)
{
    return (*out = slot(NULL, 0)) != NULL;
}
extern int peek(int **out);
void use(int *seen)
    CERASTES_REQUIRES(cerastes_owns(*seen))
    CERASTES_ENSURES(cerastes_owns(*seen) && *seen == 3)
{
    (void)slot(seen, 1);
}
