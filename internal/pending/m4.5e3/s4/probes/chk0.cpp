#include <cerastes.h>
[[cerastes::pure]] static bool le0(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] <= a[0]; }
[[cerastes::pure]] static int first(const int *a) [[cerastes::requires(cerastes_reads_range(a, 3) && cerastes_forall(le0, a, 3))]] { return a[0]; }
void f(void)
{
    int x[3] = {5, 4, 3};
    CERASTES_CHECK(first(x) == 5);
}
void g(void)
{
    int x[3] = {5, 4, 9};
    CERASTES_CHECK(first(x) == 5);
}
