#include <cerastes.h>
#include <stddef.h>
struct L0 { unsigned char c; };
struct L1 { struct L0 a; };
struct L2 { struct L1 a; };
struct L3 { struct L2 a; };
struct L4 { struct L3 a; };
struct L5 { struct L4 a; };
struct L6 { struct L5 a; };
struct L7 { struct L6 a; };
struct L8 { struct L7 a; };
struct L9 { struct L8 a; };
struct top { struct L9 a; int k; };
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct top *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct top s;
    return &s;
}
int use(void)
{
    int *a = get();
    struct top *q = where();
    q->k = 1;
    *a = 0;
    CERASTES_CHECK(q->k == 1 || q->k == 0);
    return 0;
}
