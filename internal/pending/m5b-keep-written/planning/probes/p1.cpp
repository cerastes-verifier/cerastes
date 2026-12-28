enum { W = 2 * 8 };
enum { V = 5 };
const int N = 2 * 8;
int f(int n)
{
  constexpr int x = W + 1;
  constexpr int x2 = V + 1;
  constexpr int x3 = N + 1;
  const int x4 = W + 1;
  int a[W + 1];
  int b[N + 1];
  switch (n) { case W + 1: return 1; case 3: return 2; default: break; }
  return x + x2 + x3 + x4 + (int)sizeof(a) + (int)sizeof(b);
}
