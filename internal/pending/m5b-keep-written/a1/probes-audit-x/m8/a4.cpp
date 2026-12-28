enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
int f4() { constexpr int k = 3; struct T { enum { L = [] { constexpr int j = 4; return j * W; }() }; int b : [] { return W / 2; }(); int d = [] { return W * 2; }(); static int g(int q = [] { return W * 3; }()) { return q; } }; constexpr int x = T::L + k; int a[T::L + k]; return x + (int)sizeof(a) + T::g() + T{}.d; }
