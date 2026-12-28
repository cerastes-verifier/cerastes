#include <cerastes.h>
struct item { int id; int count; int tag[2]; };
int f(const struct item *p) CERASTES_REQUIRES(cerastes_reads(*p)) { typeof(p->id) x = 5; *(int *)&x = 6; return x; }
