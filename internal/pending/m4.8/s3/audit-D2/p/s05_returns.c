#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
int a_assigned_in_loop(const int *p, const int *q, int n) CERASTES_REQUIRES(0 <= n && n <= 5 && cerastes_reads(*p) && cerastes_reads(*q))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (p == cerastes_old(p) || p == q))
  CERASTES_DECREASES(n - i)
  while (i < n) { if (i == 2) { return *p; } p = q; i = i + 1; }
  return 0;
}
