#include <cerastes.h>
#include <stddef.h>
struct two { unsigned char a; unsigned char b; unsigned char c; };
unsigned char *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
struct two *where(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{ static struct two s; return &s; }
int use(void) { unsigned char *p = get(); struct two *q = where(); q->c = 3; *p = 5; CERASTES_CHECK(q->c == 3); return 0; }
