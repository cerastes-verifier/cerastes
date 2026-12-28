enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
template <class U> int f5(U u) { constexpr U k = 3; enum { L = [k] { return (int)k * 2 + W; }() }; constexpr int x = L + 1; int a[L + 2]; return x + (int)sizeof(a) + AA<L + 3>::v + (int)u; }
template int f5(int); template int f5(long);
