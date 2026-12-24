#include <cerastes.h>
#include <stddef.h>
enum color { RED, GREEN };
enum color *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
enum color *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static enum color s;
    return &s;
}
void use(void)
{
    enum color *r = get();
    enum color *q = where();
    *q = RED;
    *r = GREEN;
    CERASTES_CHECK(*q == RED);
}
