#include <string.h>
#include <stdlib.h>
#include <cerastes.h>
#include <stddef.h>

struct S { char a[4]; char b[4]; };
struct P { int n; char a[3]; };

char g[8][4];

void global_row(void)
{
  memset(g[1], 0, 4);
}

void element_member(void)
{
  struct P v[2] = {{0, {0, 0, 0}}, {0, {0, 0, 0}}};
  memset(v[1].a, 0, 3);
}

void pointer_parameter(struct S *s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  memset(s->a, 0, 4);
}

void heap_offset(void)
{
  char *p = (char *)malloc(8);
  if (p != NULL)
  {
    memset(p + 4, 0, 4);
    free(p);
  }
}

void deep_row(void)
{
  char c[2][3][5];
  memset(c[1][2], 0, 5);
}
