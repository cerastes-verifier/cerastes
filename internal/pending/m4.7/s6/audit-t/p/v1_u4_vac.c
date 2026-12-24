#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int st_fn(const char *s) CERASTES_REQUIRES(cerastes_string(s)) CERASTES_ENSURES(cerastes_string(s));
typedef int va_fn(st_fn **t, const char *s) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL && cerastes_string(s)) CERASTES_ENSURES(cerastes_reads_range(t, 1) && cerastes_string(s));
static int len(const char *s) CERASTES_REQUIRES(cerastes_string(s)) CERASTES_ENSURES(cerastes_string(s)) { return s[0] == 'a'; }
static int im(st_fn **t, const char *s) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL && cerastes_string(s)) CERASTES_ENSURES(cerastes_reads_range(t, 1) && cerastes_string(s)) { int r = t[0](s); CERASTES_CHECK(false); return r; }
int use(void) { st_fn *h[1] = {len}; va_fn *v = im; int r = v(h, "abc"); CERASTES_CHECK(r == 99); return r; }
