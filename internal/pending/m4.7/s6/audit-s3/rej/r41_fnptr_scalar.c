#include <cerastes.h>
#include <stddef.h>
typedef int fn(int);
fn ** get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
fn * *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static fn * s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
