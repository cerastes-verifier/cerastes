#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
typedef void sink_t(struct pair *p)
    CERASTES_REQUIRES(p != NULL);
struct pair *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void where(sink_t *k)
    CERASTES_REQUIRES(k != NULL)
{
    static struct pair s;
    struct pair *g = get();
    s.a = 3;
    g->a = 5;
    CERASTES_CHECK(s.a == 3);
    k(&s);
}
