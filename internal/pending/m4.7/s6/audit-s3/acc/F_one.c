#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
typedef struct one *getter_t(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(getter_t *get) CERASTES_REQUIRES(get != NULL)
{
    struct one *r = get();
    struct one *q = where();
    q->k = 3;
    r->k = 5;
    CERASTES_CHECK(q->k == 3);
}
