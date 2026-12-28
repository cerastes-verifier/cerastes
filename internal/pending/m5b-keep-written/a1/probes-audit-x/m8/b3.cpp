enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
int g() { constexpr int k = 3; enum { L = [k] { return k * 2 + W; }() }; int a[L + 2]; return (int)sizeof(a); }
