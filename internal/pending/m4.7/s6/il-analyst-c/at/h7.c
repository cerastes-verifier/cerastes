#include <cerastes.h>
#include <stddef.h>
void f(int n)
    CERASTES_REQUIRES(n >= 0)
{
    static int s_i;
    s_i = n;
    int k = 0;
    [[cerastes::invariant(&s_i != NULL && 0 <= k && k <= n)]]
    [[cerastes::decreases(n - k)]]
    while (k < n)
    {
        k++;
    }
}
