// audit C-c D: where the old ordering text (encode.cpp:13395) could still be reached: a pure function's body
#include <cerastes.h>
CERASTES_PURE bool lt(const int *a, const int *b) CERASTES_REQUIRES(cerastes_reads(*a) && cerastes_reads(*b)) { return a < b; }
void f(const int *p, const int *q) CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && lt(p, q)) { (void)p; (void)q; }
