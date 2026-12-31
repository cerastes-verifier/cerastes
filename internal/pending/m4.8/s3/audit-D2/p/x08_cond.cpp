#include <cerastes.h>
struct l { const int low; int hi; };
int f(const struct l *p, int x) CERASTES_REQUIRES(cerastes_reads(*p)) { return x < p->low ? p->low : x; } //R
