#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>
struct B { bool f[3]; bool g; int n; };
struct Q { int *a[3]; int *b; };
struct M { int m[3]; int n; };
struct N { struct N *next; int v; };

// a bool member array kept beside a store to another bool; read as a condition only
int bool_cond(void) CERASTES_ENSURES(r, r == 7)
{
  struct B s = {{true, false, true}, false, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { s.g = true; i = i + 1; }
  if (s.f[2] && !s.f[1]) { return 7; }
  return 1;
}
// a pointer member array kept beside a store to another pointer; the kept value is itself a slot of another kept array
int ptr_slot(void) CERASTES_ENSURES(r, r == 9)
{
  struct M t = {{5, 9, 6}, 0};
  int y = 1;
  struct Q s = {{&t.m[0], &t.m[1], &t.m[2]}, &y};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { s.b = 0; t.n = i; i = i + 1; }
  return *s.a[1];
}
// the same in two loops, one after the other, and a nest
int ptr_twice(void) CERASTES_ENSURES(r, r == 9)
{
  struct M t = {{5, 9, 6}, 0};
  int y = 1;
  struct Q s = {{&t.m[0], &t.m[1], &t.m[2]}, &y};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { s.b = 0; i = i + 1; }
  i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) { t.n = j; s.b = &y; j = j + 1; }
    i = i + 1;
  }
  return *s.a[1];
}
// an array of structures that point to one another
int linked(void) CERASTES_ENSURES(r, r == 4)
{
  struct N v[3] = {{0, 2}, {0, 3}, {0, 4}};
  v[0].next = &v[1];
  v[1].next = &v[2];
  int i = 0;
  struct N z = {0, 0};
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { z.next = &z; z.v = i; i = i + 1; }
  return v[0].next->next->v;
}
