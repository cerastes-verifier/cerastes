#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct box { int in; };
typedef struct box *getter_t(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(r->in));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct pair s;
    return &s;
}
int use(getter_t *get) CERASTES_REQUIRES(get != NULL)
{
    struct box *p = get();
    struct pair *q = where();
    int *a = &q->b;
    int *b = &p->in;
    *a = 3;
    *b = 5;
    CERASTES_CHECK(*a == 3);
    return *a;
}
