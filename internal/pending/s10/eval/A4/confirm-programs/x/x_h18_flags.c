#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S {
  int x;
  int y;
};
struct W {
  struct S in[2];
  int z;
};
// the copy stands under one branch; the read after the join
int join_bad(int c)
{
  struct S a = {1, 2};
  struct S b;
  if (c > 0) {
    b = a;
  }
  return b.y;
}
int join_ok(int c)
{
  struct S a = {1, 2};
  struct S b;
  if (c > 0) {
    b = a;
  } else {
    b.y = 3;
  }
  return b.y;
}
// the source is overwritten whole by an unwritten one of an array of structures
int element_bad(int k)
    CERASTES_REQUIRES(0 <= k && k < 2)
{
  struct S v[2];
  v[0].x = 1;
  v[0].y = 2;
  struct S b = v[k];
  return b.y;
}
// a compound literal leaves no member out: C zero-fills
int literal_ok(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct S b;
  b = (struct S){.x = 4};
  return b.y;
}
// fields of a nested array of structures
int nested_bad(void)
{
  struct W w;
  w.z = 0;
  w.in[0].x = 1;
  w.in[0].y = 1;
  w.in[1].x = 1;
  struct W u = w;
  return u.in[1].y;
}
// the loop copies only when a condition holds
int loop_bad(int c)
{
  struct S a = {1, 2};
  struct S b;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == c) {
      b = a;
    }
    i++;
  }
  return b.y;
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
