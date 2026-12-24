#include <cerastes.h>
#include <stddef.h>
__int128 *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
__int128 *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static __int128 s; return &s; }
int use(void) { __int128 *p = get(); __int128 *q = where(); *q = 3; *p = 5; CERASTES_CHECK(*q == 3); return 0; }
