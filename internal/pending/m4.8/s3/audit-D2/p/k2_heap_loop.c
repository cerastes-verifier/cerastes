#include <cerastes.h>
#include <stdlib.h>
int k2_free_in_loop(int n) CERASTES_REQUIRES(3 <= n && n < 9)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) { return 0; }
  *p = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i)
  while (i < n) { if (i == 2) { int x = *p; free(p); return x; } i = i + 1; }
  free(p);
  return 0;
}
int k2_value(int n) CERASTES_REQUIRES(3 <= n && n < 9) CERASTES_ENSURES(r, r == 5 || r == 0)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) { return 0; }
  *p = 5;
  int i = 0; int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= n) CERASTES_DECREASES(n - i)
  while (i < n) { t = i; i = i + 1; }
  t = *p;
  free(p);
  return t;
}
struct buffer { int data[4]; int len; };
int k2_calloc_fill(void) CERASTES_ENSURES(r, r <= 1)
{
  struct buffer *b = (struct buffer *)calloc(1, sizeof(struct buffer));
  if (b == NULL) { return -1; }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4) CERASTES_DECREASES(4 - i)
  while (i < 4) { b->data[i] = 0; i = i + 1; }
  int x = b->data[0];
  free(b);
  return x == 0 ? 0 : 1;
}
