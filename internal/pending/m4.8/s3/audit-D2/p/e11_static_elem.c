#include <cerastes.h>
#include <stdlib.h>
struct buffer { int data[4]; int len; };
int *f(void) CERASTES_ENSURES(r, cerastes_owns(*r))
{ static struct buffer s; return &s.data[1]; }
