#include <cerastes.h>
#include <stdlib.h>
struct board { int n; int m[2][2]; };
int f(const struct board *p) CERASTES_REQUIRES(p == NULL || cerastes_reads(*p))
{ return p == NULL ? 0 : p->n; }
