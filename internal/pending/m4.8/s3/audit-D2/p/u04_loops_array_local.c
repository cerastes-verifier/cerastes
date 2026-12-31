#include <cerastes.h>
#include <stdlib.h>
#include <string.h>
struct pt { int x; int y; };
/* the Arrays section: an array keeps its elements when ... no call that may write that type, unless given the address of another local */
void set(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { *p = 1; }
int a_call_local(void) CERASTES_ENSURES(r, r == 5)
{
  int a[2] = {5, 6}; int x = 0; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { set(&x); i = i + 1; }
  return a[0];
}
int b_ptr_write(int *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q) && r == 5)
{
  int a[2] = {5, 6}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { *q = 1; i = i + 1; }
  return a[0];
}
int c_ptr_member_write(struct pt *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(r, cerastes_owns(*q) && r == 5)
{
  int a[2] = {5, 6}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { q->x = 1; i = i + 1; }
  return a[0];
}
int d_global_write(void) CERASTES_ENSURES(r, r == 5)
{
  static int s; int a[2] = {5, 6}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { s = i; i = i + 1; }
  return a[0];
}
int e_other_array(void) CERASTES_ENSURES(r, r == 5)
{
  int b[4]; int a[2] = {5, 6}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i)
  while (i < 3) { b[i] = i; i = i + 1; }
  return a[0];
}
