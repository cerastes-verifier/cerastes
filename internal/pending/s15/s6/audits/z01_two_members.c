#include <cerastes.h>
#include <stddef.h>
struct item {
  const int id;
  int count;
};
struct two {
  const int top;
  struct item x[2];
  int mid;
  struct item y[3];
  const int tag[2];
};
static struct two gt = {1, {{1, 2}, {3, 4}}, 5, {{1, 2}, {3, 4}, {5, 6}}, {7, 8}};
int pick(void) CERASTES_REQUIRES(true);

static int right(struct two *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  struct two t = {1, {{1, 2}, {3, 4}}, 5, {{1, 2}, {3, 4}, {5, 6}}, {7, 8}};
  t.x[1].count = 1;
  t.y[2].count = 1;
  t.mid = 2;
  p->x[1].count = 1;
  p->y[2].count = 1;
  p->mid = 2;
  return t.y[2].id + t.x[1].id + t.top + t.tag[1];
}
static void local(void)
{
  struct two t = {1, {{1, 2}, {3, 4}}, 5, {{1, 2}, {3, 4}, {5, 6}}, {7, 8}};
  int c = pick();
  if (c == 1) {
    *(int *)&t.x[1].id = 9;  // BAD
  } else if (c == 2) {
    *(int *)&t.y[2].id = 9;  // BAD
  } else if (c == 3) {
    *(int *)&t.top = 9;  // BAD
  } else if (c == 4) {
    *(int *)&t.tag[1] = 9;  // BAD
  } else if (c == 5) {
    *(int *)&t.y[0].id = 9;  // BAD
  }
}
static void pointee(struct two *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int c = pick();
  if (c == 1) {
    *(int *)&p->x[1].id = 9;  // BAD
  } else if (c == 2) {
    *(int *)&p->y[2].id = 9;  // BAD
  }
}

int main(void)
{
  int c = pick();
  gt.y[2].count = 3;
  if (c == 1) {
    *(int *)&gt.x[1].id = 9;  // BAD
  } else if (c == 2) {
    *(int *)&gt.y[2].id = 9;  // BAD
  }
  return 0;
}
