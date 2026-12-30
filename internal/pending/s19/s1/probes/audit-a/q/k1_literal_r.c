#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == 0 || r == 1);
int peek(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
void bump(int *p) CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 1000) CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1);
int *get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int *p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));
void put(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(true);

int first(const char *s, int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(s, n)) CERASTES_ENSURES(r, cerastes_reads_range(s, n) && (r == 0 || r == 1));
int f(const char *s) CERASTES_REQUIRES(cerastes_reads_range(s, 4)) CERASTES_ENSURES(r, cerastes_reads_range(s, 4)) { const char *t = "abc"; return (first(s, 4) == first("abc", 4)) + (first(t, 4) == first(s + 1, 3)); }
