#include <cerastes.h>
#include <stddef.h>
int peek(const int *p, int n)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n >= 0)
CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 0)
{ return 0; }
void keep_slot(const int *x)
CERASTES_REQUIRES(cerastes_reads(*x))
CERASTES_ENSURES(cerastes_live(x))
{ }
void f_literal(const int *p, int n)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
    keep_slot(&p[1]);
    int v = peek(p, 0);
    CERASTES_CHECK(v == 1); // FALSE 1
}
void f_literal_two(const int *p, int n)
CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
    keep_slot(&p[1]);
    int v = peek(p, 2);
    CERASTES_CHECK(v == 1); // FALSE 2
}
int main(void)
{
    int a[3] = {1, 2, 3};
    f_literal(a, 3);
    f_literal_two(a, 3);
    return 0;
}
