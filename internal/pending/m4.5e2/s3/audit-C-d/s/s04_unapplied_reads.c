// audit C-d item 3; expected: R?
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int getx(const struct P *a) CERASTES_REQUIRES(cerastes_reads(*a)) { return a->x; }
