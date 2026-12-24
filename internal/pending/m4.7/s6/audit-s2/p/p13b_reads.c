#include <cerastes.h>
#include <stddef.h>
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));
int *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static int s; return &s; }
int use(void) { int *p = get(); int *q = where(); *q = 0; int a = *p; *q = 1; CERASTES_CHECK(*p == a); return 0; }
