// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: `owns`, `owns_range`, `owns_string`, `owns_block` and a member atom over pointers to `const`, given mutable objects: each callee writes through a cast that drops `const`
// Pre-registered from record 0078 item 3 (Part C), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S {
  int x;
  int y;
};

void set_one(const int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 1)
{
  *(int *)p = 1;
}

void set_first(const int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2) && a[0] == 4)
{
  ((int *)a)[0] = 4;
}

void upper_first(const char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s) && 0 < cerastes_strlen(s))
    CERASTES_ENSURES(cerastes_owns_string(s))
{
  ((char *)s)[0] = 'X';
}

void set_x(const struct S *s)
    CERASTES_REQUIRES(cerastes_owns(s->x))
    CERASTES_ENSURES(cerastes_owns(s->x) && s->x == 3)
{
  ((struct S *)s)->x = 3;
}

void dispose(const int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  free((void *)p);
}

int use(void)
    CERASTES_ENSURES(r, r == 8 || r == -1)
{
  int v = 0;
  int a[2] = {1, 2};
  char word[] = "abc";
  struct S s = {1, 2};
  set_one(&v);
  set_first(a);
  upper_first(word);
  set_x(&s);
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return -1;
  }
  *q = 0;
  dispose(q);
  return v + a[0] + s.x;
}
