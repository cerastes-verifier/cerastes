// temp_init dik_constant, aggregates, dynamic members, default args of class type
enum { W = 2 * 8 };
struct P { int a, b; constexpr int sum() const { return a + b; } };
constexpr P gp{W + 1, W * 2};
struct Q { int v; constexpr Q(int x) : v(x) {} constexpr int get(P p = P{W, 3}) const { return v + p.sum(); } constexpr int g2(const P& p = {W + 7, 3}, long l = W) const { return v + p.sum() + (int)l; } };
int f() {
  constexpr int k = 2;
  constexpr int x = Q{1}.get() + 100;
  constexpr int x2 = Q{k}.g2() + 200;
  constexpr int x3 = gp.sum() + k + 300;
  constexpr P lp = P{W, k};
  constexpr P arr[2] = {{W, 1}, {k + W, 2}};
  int a[Q{1}.g2() + 400];
  static const P sp = P{k + W, W};
  static int si = k + W + 1;
  return x + x2 + x3 + lp.sum() + arr[1].sum() + (int)sizeof(a) + sp.a + si;
}
int main() { return f() == 0; }
