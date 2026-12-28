enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
int g(int x) { constexpr int k = 3; enum { L = [k] { return k * 2 + W; }() }; switch (x) { case L + 1: return 1; } return 2; }
