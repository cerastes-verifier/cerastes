#include <cerastes.h>
#include <stddef.h>
typedef int fn(int); struct f { fn *a; fn *b; };
fn ** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct f *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct f s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
