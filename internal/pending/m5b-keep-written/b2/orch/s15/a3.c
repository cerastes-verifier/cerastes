#include <cerastes.h>
struct item { int id; int count; int tag[2]; };
int f(const struct item *p) CERASTES_REQUIRES(cerastes_reads(*p)) { __typeof__(p->tag[0]) x = 5; *(int *)&x = 6; return x; }
