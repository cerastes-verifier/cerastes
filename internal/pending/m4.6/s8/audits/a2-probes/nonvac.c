#include <string.h>
#include <cerastes.h>
#include <stddef.h>

struct S
{
  char a[4];
  char b[4];
};

struct P
{
  int n;
  char a[3];
};

void v_row(void)
{
  char m[2][4];
  strcpy(m[0], "abc");
  CERASTES_CHECK(m[0][2] == 'd');
}

void v_member(void)
{
  struct S s;
  strcpy(s.a, "abc");
  CERASTES_CHECK(s.a[2] == 'd');
}

void v_element(void)
{
  struct P v[2] = {{0, {1, 1, 1}}, {0, {1, 1, 1}}};
  memset(v[1].a, 0, 3);
  CERASTES_CHECK(v[1].a[2] == 1);
}

void v_param(struct S* s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  memset(s->a, 'x', 4);
  CERASTES_CHECK(s->a[3] == 'y');
}

void v_local(void)
{
  char m[2][4];
  char src[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  char* p = m[0];
  memcpy(p, src, 4);
  CERASTES_CHECK(m[0][3] == 5);
}

void rows_memset_fit(char (*m)[4], int n)
    CERASTES_REQUIRES(cerastes_owns_range(m, n) && n >= 2)
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  memset(m[1], 0, 4);
  CERASTES_CHECK(m[1][3] == 0);
}
