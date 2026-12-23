#include <cerastes.h>
#include <stddef.h>

typedef int sum_fn(const int a[], int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n));
int main(void) { return 0; }
