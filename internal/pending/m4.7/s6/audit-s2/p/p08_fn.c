#include <cerastes.h>
#include <stddef.h>
typedef int fn_t(int);
int inc(int x) CERASTES_REQUIRES(x < 100) { return x + 1; }
fn_t **get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
fn_t **where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static fn_t *s; return &s; }
int use(void)
{
    fn_t **p = get();
    fn_t **q = where();
    *q = NULL;
    *p = inc;
    CERASTES_CHECK(*q == NULL);
    return 0;
}
