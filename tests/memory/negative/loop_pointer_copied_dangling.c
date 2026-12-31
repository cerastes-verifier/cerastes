// expect: error lifetime @ L33
// expect: error lifetime @ L34
// expect: error lifetime @ L52
// expect: error lifetime @ L55
// expect: error lifetime @ L74
// expect: error lifetime @ L75
// mode: c23, c++20
// twin: tests/memory/loop_pointer_copied.c
// Pins: record 0086 item 10 (c) (2240): copies of a pointer to an ended object: the copy's own row and the row at the pass; a chain and an assignment used as a value keep it
// From record 0086 item 10 (S19 Part C), written after its code
#include <cerastes.h>
#include <stddef.h>

void sinki(int *)
{
  (void)0;
}

void copy(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int x = 0;
    q = &x;
    i = i + 1;
  }
  int *r = q;
  sinki(r);
}

void chain(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int x = 0;
    q = &x;
    i = i + 1;
  }
  int *r;
  r = q;
  int *s = r;
  int *t;
  sinki((t = s));
  sinki(t);
}

void inside(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int *q = &p[0];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n)
  {
    int x = 0;
    q = &x;
    i = i + 1;
  }
  int *t;
  int *u = (t = q);
  sinki(t);
  sinki(u);
}
