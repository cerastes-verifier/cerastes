#include <cerastes.h>

struct item {
  int id;
  int count;
};

struct tagged {
  int tag[4];
  int n;
};

struct outer {
  struct item in;
  int m;
};

int arr(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct item a[2] = {{1, 2}, {3, 4}};
  a[0].count = 9;
  return a[1].id;
}

int tags(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct tagged s = {{1, 2, 3, 4}, 0};
  s.n = 1;
  return s.tag[2];
}

int nested(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct outer o = {{1, 2}, 3};
  o.m = 4;
  o.in.count = 5;
  return o.in.id;
}

int byval(struct item p)
    CERASTES_REQUIRES(p.id == 5 && p.count == 6)
    CERASTES_ENSURES(r, r == 5)
{
  p.count = 7;
  return p.id;
}

int copy(struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && p->id == 2)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == 2)
{
  struct item t = *p;
  t.count = 0;
  return t.id;
}
