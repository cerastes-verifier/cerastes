#include <cerastes.h>
struct S { int x; int y; };
struct T { int *p; int *q; };
int g_h(int v) [[cerastes::ensures(r, r == v)]] { return v; }
int k1(struct S *s, int *arr)
[[cerastes::requires(cerastes_owns(*s) && cerastes_owns_range(arr, 4))]]
[[cerastes::ensures(cerastes_owns(*s) && cerastes_owns_range(arr, 4))]]
{
    int *a = &s->x;
    int *b = &s->y;
    arr[a < b] = 3;
    int r = arr[a < b];
    r = arr[(a < b) + 1];
    r = *(arr + (a < b));
    arr[a < b]++;
    return r;
}
int k2(struct S *s, int c)
[[cerastes::requires(cerastes_owns(*s))]]
[[cerastes::ensures(cerastes_owns(*s))]]
{
    int *a = &s->x;
    int *b = &s->y;
    int r = c && a < b && c > 1 && b > a;
    r = (c || a < b) ? (b < a) : (a <= b);
    r = !(a < b) || !(b < a);
    r = (a < b) == (b > a);
    r = ((a < b) ? a : b) <= ((b < a) ? a : b);
    switch (a < b) { case 0: r = 1; break; default: r = 2; }
    r += a < b;
    if (c) { if (a < b) r = 3; else r = 4; }
    (void)(a < b);
    return a < b;
}
int k3(struct T *t, int *z)
[[cerastes::requires(cerastes_owns(*t) && cerastes_live(z) && t->p == z && t->q == z)]]
[[cerastes::ensures(cerastes_owns(*t))]]
{
    int r = t->p < t->q;
    t->p = z;
    r = t->p < t->q;
    r = t->p <= z && g_h(1) && t->p >= z;
    return r;
}
int k4(int *p, int n)
[[cerastes::requires(0 <= n && n <= 100 && cerastes_owns_range(p, n))]]
[[cerastes::ensures(cerastes_owns_range(p, n))]]
{
    int s = 0;
    int k = n;
    int *e = p + n;
    int *i = p;
    [[cerastes::invariant(p <= i && i <= e && 0 <= k && k <= n)]]
    [[cerastes::decreases(k)]]
    while (i < e && k > 0)
    {
        s = s < 10 ? s + 1 : s;
        ++i;
        --k;
    }
    [[cerastes::invariant(k >= 0)]]
    [[cerastes::decreases(k)]]
    for (; !(e < p) && k > 0; --k) { s = 2; }
    [[cerastes::invariant(k >= 0)]]
    [[cerastes::decreases(k)]]
    do { s = 1; if (k > 0) --k; } while (k > 0 && (e < p || e > p));
    return s;
}
