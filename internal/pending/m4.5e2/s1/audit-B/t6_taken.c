// audit B probe: trap 6 for a parameter whose address is taken and that is stepped through the alias (a Store, which scan_assigned does not see)
// every t* function claims the FORMAL's element, which is wrong after the step: each must fail; the ok* functions claim the true value
#include <cerastes.h>
#include <stddef.h>

int t1_no_loop(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2 && p[0] == 10 && p[1] == 20)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 10)
{
  int **pp = &p;
  (*pp)++;
  return *p;
}

int t2_loop_after(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2 && p[0] == 10 && p[1] == 20)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 10)
{
  int **pp = &p;
  (*pp)++;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    i++;
  }
  return *p;
}

int t3_loop_reads(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2 && p[0] == 10 && p[1] == 20)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 10)
{
  int **pp = &p;
  (*pp)++;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    s = p[0];
    i++;
  }
  return s;
}

int t4_preexisting_store(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2 && p[0] == 10 && p[1] == 20)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 10)
{
  int **pp = &p;
  *pp = &p[1];
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    s = p[0];
    i++;
  }
  return s;
}

int ok3_loop_reads(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2 && p[0] == 10 && p[1] == 20)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 20)
{
  int **pp = &p;
  (*pp)++;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    s = p[0];
    i++;
  }
  return s;
}
