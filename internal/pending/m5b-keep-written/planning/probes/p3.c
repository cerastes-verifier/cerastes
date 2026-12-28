enum { W = 2 * 8 };
static const int N = 2 * 8;
struct P { int x; int y; };
int f(int n)
{
  static const int x2 = W + 1;
  const int x3 = W + 1;
  int a[W + 1];
  struct P p = {W + 1};
  static struct P q = {.y = W + 1};
  static_assert(W + 1 == 17, "");
  switch (n) { case W + 1: return 1; default: break; }
  return x2 + x3 + (int)sizeof(a) + p.x + q.y + (int)sizeof(char[W + 1]);
}
