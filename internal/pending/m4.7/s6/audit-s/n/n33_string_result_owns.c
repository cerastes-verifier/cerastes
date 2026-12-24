#include <cerastes.h>
#include <stddef.h>
struct A { char c; char d; };
struct A *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static struct A s;
    return &s;
}
char *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_string(r));
void use(void)
{
    char *p = get();
    struct A *q = where();
    q->c = 0;
    (void)p;
}
