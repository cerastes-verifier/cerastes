#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct B { int a[4]; int n; };
void keep_slot(const int *x)
CERASTES_REQUIRES(cerastes_reads(*x))
CERASTES_ENSURES(cerastes_live(x))
{ }
void after_loop_empty(const int *p, int n)
CERASTES_REQUIRES((n == 0 || cerastes_reads_range(p, n)) && n == 0)
{
    int x = 1;
    keep_slot(&x);
    int s = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n && s == 0) CERASTES_DECREASES(n - i)
    for (i = 0; i < n; i++) {
        if (p[i] == 7) { s = 0; }
    }
    CERASTES_CHECK(s == 1); // FALSE 1
}
void after_loop_range(const int *p, int n, int m)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && n < 100 && m == 0)
{
    keep_slot(&p[1]);
    int s = 0;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n && s == 0) CERASTES_DECREASES(n - i)
    for (i = 0; i < n; i++) {
        if (p[i] == 7) { s = 0; }
    }
    CERASTES_CHECK(s == 1); // FALSE 2
}
void in_loop(const int *p, int n, int m)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && n < 100 && m == 0)
{
    keep_slot(&p[0]);
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i)
    for (i = 0; i < n; i++) {
        int y = p[i];
        int z = p[n - 1 - i];
        CERASTES_CHECK(i != 1); // FALSE 3
    }
}
void keep_char(const char *x)
CERASTES_REQUIRES(cerastes_reads(*x))
CERASTES_ENSURES(cerastes_live(x))
{ }
void heap_loop(int v, const char *c)
CERASTES_REQUIRES(0 <= v && v < 100 && cerastes_reads(*c))
{
    struct B *p = (struct B *)calloc(1, sizeof(struct B));
    if (p == NULL) {
        return;
    }
    keep_char(c);
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 4) CERASTES_DECREASES(4 - i) while (i < 4) {
        int w = p->a[i];
        CERASTES_CHECK(i != 3); // FALSE 4
        i++;
    }
    CERASTES_CHECK(i != 4); // FALSE 5
    abort();
}
