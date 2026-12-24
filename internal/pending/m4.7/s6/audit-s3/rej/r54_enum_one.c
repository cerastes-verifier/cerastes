#include <cerastes.h>
#include <stddef.h>
enum e { A, B }; struct x { enum e a; enum e b; };
enum e * get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct x *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct x s;
    return &s;
}
void use(void)
{
    (void)get();
    (void)where();
}
