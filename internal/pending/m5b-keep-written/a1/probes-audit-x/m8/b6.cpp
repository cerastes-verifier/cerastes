enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
int g() { constexpr int k = 3; constexpr int x = [k] { return k * 2 + W; }() + W; int a[[k] { return k * 2 + W; }() + W]; return x + (int)sizeof(a); }
