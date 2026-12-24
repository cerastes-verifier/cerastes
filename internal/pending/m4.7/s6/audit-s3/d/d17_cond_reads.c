#include <cerastes.h>
#include <stddef.h>
struct one { int k; };
struct one *get(int f)
    CERASTES_ENSURES(r, r != NULL && (f != 0 ? cerastes_owns(*r) : cerastes_reads(*r)));
struct one *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct one s;
    return &s;
}
void use(int f)
{
    struct one *r = get(f);
    struct one *q = where();
    CERASTES_CHECK(r != q);
}
