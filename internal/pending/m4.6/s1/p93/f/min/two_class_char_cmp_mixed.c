#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_at(int k, const char *a, const char *b, int n) { return !(0 <= k && k < n) || a[k] == b[k]; }
void check_only(char *dst, const char *src, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_at, dst, src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_at, dst, src, n))
{
}
