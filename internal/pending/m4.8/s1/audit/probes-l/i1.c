#include <cerastes.h>
int i1(int *p, int *arr)
[[cerastes::requires(cerastes_owns_range(p, 2) && cerastes_owns_range(arr, 2))]]
[[cerastes::ensures(cerastes_owns_range(p, 2) && cerastes_owns_range(arr, 2))]]
{
    int *a = p;
    int *b = p + 1;
    arr[a < b] = 3;
    int r = arr[1];
    [[cerastes::check(r == 3)]];
    return r;
}
