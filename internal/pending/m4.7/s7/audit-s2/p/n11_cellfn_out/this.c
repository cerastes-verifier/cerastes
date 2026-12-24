#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
typedef int cb(int);
struct o { cb *f; };
struct o *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
int *where(void)
    CERASTES_ENSURES(r, r != NULL)
{
    static int s;
    return &s;
}
void u(void)
    CERASTES_ENSURES(1 == 1)
{
    get()->f = NULL;
}
