#include <cerastes.h>
int first(const char *s) CERASTES_REQUIRES(cerastes_reads_range(s, 1)) { return s[0]; }
const char *name(void) { return "abc"; }
int rec(const char *s, int n) CERASTES_REQUIRES(0 <= n && n <= 5 && cerastes_reads_range(s, 2)) CERASTES_ENSURES(cerastes_reads_range(s, 2)) CERASTES_DECREASES(n)
{ if (n == 0) { return s[0]; } return rec("ab", n - 1); }
void caller(void) { name(); }
