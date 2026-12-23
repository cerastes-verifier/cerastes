#include <cerastes.h>
struct pt { int x; };
int g;
CERASTES_PURE int val(struct pt *p);
int caller(struct pt *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p)) { int a = val(p); int b = val(p); CERASTES_CHECK(a == b); return a; }
