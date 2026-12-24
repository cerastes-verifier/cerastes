#include <cerastes.h>
#include <stddef.h>
struct pair { int a; int b; };
struct box { int in; };
struct box *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(r->in));
struct pair *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r))
{
    static struct pair s;
    return &s;
}
int use(void)
{
    struct box *p = get();
    struct pair *q = where();
    int *a = &q->b;
    int *b = &p->in;
    CERASTES_CHECK(a != b);
    return a != b;
}
