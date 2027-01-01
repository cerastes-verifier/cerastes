#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int takep(const int *q, int k)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}
int drop(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p) && p != NULL)
    CERASTES_ENSURES(r, r == 1)
{
  free(p);
  return 1;
}
int rd(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
int div_inside(int a)
{
  int x = 0;
  int z = 0;
  return (a != 0 || (bump(&x), 100 / z) > 0);
}
int div_after(int a)
{
  int x = 0;
  int z = 0;
  return ((a != 0 || bump(&x) > 0) && 100 / z > 0);
}
int overflow_inside(int a)
{
  int x = 0;
  int z = 2147483647;
  return (a != 0 || (bump(&x), z + 1) > 0);
}
int overflow_after(int a)
{
  int x = 0;
  int z = 2147483647;
  return (a != 0 || bump(&x) > 0) + z > 0;
}
int uninit_after(int a)
{
  int z;
  return (a == 0 || (z = 1) > 1) ? 1 : z;
}
int uninit_when_true(int a)
{
  int z;
  return (a == 0 || (z = 1) > 0) ? z : 0;
}
int perm_after(int a)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 1;
  return ((a == 1000 || drop(p) == 1) && *p == 1);
}
int lifetime_after(int a)
{
  int d = 0;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  return ((a == 1000 || (free(p), 1) == 1) && p == &d);
}
int leak_after(int a)
{
  int *p = NULL;
  int r = (a != 0 || (p = (int *)malloc(sizeof(int))) != NULL);
  return r;
}
