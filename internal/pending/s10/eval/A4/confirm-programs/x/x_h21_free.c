#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S {
  int x;
  int y;
};
struct node {
  struct node *next;
  int value;
};
int g;
int second_member_bad(void)
{
  struct S *s = (struct S *)malloc(sizeof(struct S));
  if (s == NULL) {
    return 0;
  }
  free(&s->y);
  return 0;
}
int element_bad(size_t n, size_t k)
    CERASTES_REQUIRES(2 <= n && n < 100 && k < n)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  free(p + k);
  return 0;
}
int moved_bad(size_t n)
    CERASTES_REQUIRES(2 <= n && n < 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  p[0] = 1;
  p++;
  free(p);
  return 0;
}
int moved_back_ok(size_t n)
    CERASTES_REQUIRES(2 <= n && n < 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int *q = p + 1;
  q = q - 1;
  free(q);
  return 0;
}
void local_bad(void)
{
  int x = 1;
  int *p = &x;
  free(p);
}
void global_bad(void)
{
  free(&g);
}
// both branches free on one path
int twice_bad(int c)
{
  int *p = (int *)malloc(sizeof(int));
  int *q = p;
  if (c > 0) {
    free(p);
  }
  free(q);
  return 0;
}
// the pointer value is used after the free
int value_bad(void)
{
  int *p = (int *)malloc(sizeof(int));
  int *q = p;
  free(p);
  return q == NULL;
}
// freed in a loop
void loop_bad(void)
{
  int *p = (int *)malloc(sizeof(int));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    free(p);
    i++;
  }
}
// the next node's pointer read after its node is freed
int next_bad(void)
{
  struct node *a = (struct node *)calloc(1, sizeof(struct node));
  if (a == NULL) {
    return 0;
  }
  a->next = NULL;
  free(a);
  return a->next == NULL;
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
