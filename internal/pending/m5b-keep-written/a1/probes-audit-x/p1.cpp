// lambda bound names outer auto constexpr and a file-scope constant with an expression
enum { V = 5 };
enum { W = 2 * 8 };
template <int N> struct A { static constexpr int v = N; };
int outer_v() { constexpr int k = 3; auto l = [] { int a[k + V + 100]; return (int)sizeof(a) + A<k + V + 200>::v; }; return l(); }
int outer_w() { constexpr int k = 3; auto l = [] { int a[k + W + 100]; return (int)sizeof(a) + A<k + W + 200>::v; }; return l(); }
int gen_w() { constexpr int k = 3; auto l = [](auto x) { int a[k + W + 300]; constexpr int z = k + W + 400; return (int)sizeof(a) + z + A<k + W + 500>::v; }; return l(1); }
int sw(int n) { constexpr int k = 3; auto l = [](int n) { switch (n) { case k + W + 600: return 1; } return 2; }; return l(n); }
