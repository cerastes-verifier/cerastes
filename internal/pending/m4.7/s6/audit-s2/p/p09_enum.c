#include <cerastes.h>
#include <stddef.h>
enum color { RED, GREEN };
enum color *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
enum color *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static enum color s; return &s; }
int use(void)
{
    enum color *p = get();
    enum color *q = where();
    *q = RED;
    *p = GREEN;
    CERASTES_CHECK(*q == RED);
    return 0;
}
