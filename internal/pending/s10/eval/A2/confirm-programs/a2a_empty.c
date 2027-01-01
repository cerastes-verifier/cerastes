#include <cerastes.h>
#include <stddef.h>
struct W { int a[3]; int n; };
int peek(const int *p, int n)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n >= 0)
CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 0)
{ return 0; }
int peek_m(int a[][2][3], int n)
CERASTES_REQUIRES(cerastes_reads_range(a, n) && n >= 0)
CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == 0)
{ return 0; }
int peek_w(const struct W *p, int n)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n >= 0)
CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 0)
{ return 0; }
void keep_slot(const int *x)
CERASTES_REQUIRES(cerastes_reads(*x))
CERASTES_ENSURES(cerastes_live(x))
{ }
void f_zero(const int *p, int n, int m)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && m == 0)
{
    keep_slot(&p[1]);
    int v = peek(p, m);
    CERASTES_CHECK(v == 1); // FALSE 1
}
void f_zero_end(const int *p, int n, int m)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && m == 0)
{
    keep_slot(&p[1]);
    int v = peek(p + n, m);
    CERASTES_CHECK(v == 1); // FALSE 2
}
void f_zero_mat(int a[][2][3], int n, int m)
CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && m == 0)
{
    keep_slot(&a[1][1][2]);
    int v = peek_m(a, m);
    CERASTES_CHECK(v == 1); // FALSE 3
}
void f_zero_struct(const struct W *p, int n, int m)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && m == 0)
{
    keep_slot(&p[1].a[2]);
    int v = peek_w(p, m);
    CERASTES_CHECK(v == 1); // FALSE 4
}
void f_zero_then_full(const int *p, int n, int m)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && m == 0)
{
    keep_slot(&p[1]);
    int v = peek(p, m);
    keep_slot(&p[0]);
    int w = peek(p, n);
    int u = peek(p + 1, m);
    CERASTES_CHECK(v + w + u == 1); // FALSE 5
}
void f_zero_null(const int *p, int n, int m)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1 && m == 0)
{
    keep_slot(&p[1]);
    int v = peek(NULL, m);
    CERASTES_CHECK(v == 1); // FALSE 6
}
