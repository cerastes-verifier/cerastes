#include <cerastes.h>
#include <stdlib.h>
struct buffer { int data[4]; int len; };
int f(const struct buffer *p) CERASTES_REQUIRES(cerastes_reads(p->data) && p->data[0] == 5) CERASTES_ENSURES(r, cerastes_reads(p->data) && r == 5 && p->data[0] == 5)
{ return p->data[0]; }
int f2(const struct buffer *p) CERASTES_REQUIRES(cerastes_reads(p->data) && p->data[0] >= 0) CERASTES_ENSURES(r, cerastes_reads(p->data) && r == p->data[0])
{ return p->data[0]; }
