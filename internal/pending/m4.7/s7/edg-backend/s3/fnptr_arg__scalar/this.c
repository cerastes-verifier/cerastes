#include <cerastes.h>
#include <stddef.h>
typedef void sink_t(int *p)
    CERASTES_REQUIRES(p != NULL);
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(sink_t *k)
    CERASTES_REQUIRES(k != NULL)
{
    static int s;
    int *g = get();
    s = 3;
    *g = 5;
    CERASTES_CHECK(s == 3);
    k(&s);
}
