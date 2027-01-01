#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct A {
  int a[2];
  int n;
};
struct T {
  struct A v[2];
  int m[2][3];
};
struct T g;
// inside the allocation, past the member's own bound
int heap_bad(int j)
    CERASTES_REQUIRES(j == 2)
{
  struct A *p = (struct A *)calloc(1, sizeof(struct A));
  if (p == NULL) {
    return 0;
  }
  int r = p->a[j];
  free(p);
  return r;
}
int heap_ok(int j)
    CERASTES_REQUIRES(0 <= j && j < 2)
{
  struct A *p = (struct A *)calloc(1, sizeof(struct A));
  if (p == NULL) {
    return 0;
  }
  int r = p->a[j];
  free(p);
  return r;
}
// a row pointer runs into the next row
int row_bad(void)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  int *q = m[0];
  return *(q + 3);
}
int row_ok(void)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  int *q = m[0];
  return *(q + 2);
}
// a negative inner index lands in the element before
int negative_bad(int j)
    CERASTES_REQUIRES(j == -1)
{
  int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  return m[1][j];
}
// a matrix parameter
int param_bad(int a[][3], int j)
    CERASTES_REQUIRES(j == 3 && cerastes_reads_range(a, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2))
{
  return a[0][j];
}
int param_ok(int a[][3], int j)
    CERASTES_REQUIRES(0 <= j && j < 3 && cerastes_reads_range(a, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2))
{
  return a[0][j];
}
// a pointer walks from one member's array into the next element
int walk_bad(void)
{
  struct A v[2] = {{{1, 2}, 3}, {{4, 5}, 6}};
  int *q = &v[0].a[1];
  q++;
  return *q;
}
// one past the array is fine, two past is not, even unread
int form_bad(void)
{
  struct A s = {{1, 2}, 3};
  int *q = s.a + 1;
  q = q + 2;
  return q != NULL;
}
// a member array of a global
int global_bad(int j)
    CERASTES_REQUIRES(j == 2 && cerastes_owns(g.m))
    CERASTES_ENSURES(r, cerastes_owns(g.m))
{
  g.m[0][j + 1] = 1;
  return 0;
}
int main(void)
{
  return 0;
}

struct s10cell {
  int x;
};

CERASTES_PREDICATE bool s10cell(struct s10cell *c)
{
  return cerastes_owns_block(c);
}

void s10cell_touch(struct s10cell *c)
    CERASTES_REQUIRES(s10cell(c))
    CERASTES_ENSURES(s10cell(c))
{
  CERASTES_UNFOLD(s10cell(c));
  c->x = 1;
  CERASTES_FOLD(s10cell(c));
}
