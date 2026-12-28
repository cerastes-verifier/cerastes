#include <cerastes.h>
struct item { int id; int count; int tag[2]; };
int f(const struct item *p) CERASTES_REQUIRES(cerastes_reads(*p)) { __auto_type y = p->id; return y; }
