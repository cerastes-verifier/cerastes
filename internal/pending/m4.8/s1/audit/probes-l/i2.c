#include <cerastes.h>
void set2(int *q)
[[cerastes::requires(cerastes_owns_range(q, 2))]]
[[cerastes::ensures(cerastes_owns_range(q, 2) && q[0] == 1)]]
{
    q[0] = 1;
}
void set1(int *q)
[[cerastes::requires(cerastes_owns(*q))]]
[[cerastes::ensures(cerastes_owns(*q) && *q == 1)]]
{
    *q = 1;
}
int i2(int *p, int *arr)
[[cerastes::requires(cerastes_owns_range(p, 2) && cerastes_owns_range(arr, 4))]]
[[cerastes::ensures(cerastes_owns_range(p, 2) && cerastes_owns_range(arr, 4))]]
{
    int *a = p;
    int *b = p + 1;
    set2(arr + (a < b));
    set1(&arr[a < b]);
    set2(&arr[a < b]);
    int loc[2] = {a < b, b < a};
    return loc[a < b];
}
