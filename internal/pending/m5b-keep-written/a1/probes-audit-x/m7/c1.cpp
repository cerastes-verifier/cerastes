extern "C" int printf(const char*, ...);
enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
int f1() { constexpr int k = 3; enum { L = [k] { return k * 2 + W; }() }; constexpr int x = L + 1; int a[L + 2]; switch (x) { case L + 1: return (int)sizeof(a) + AA<L + 3>::v; } return 0; }
int f2() { static constexpr int s = 3; enum { L = [] { return s * 2 + W; }() }; constexpr int x = L + 1; int a[L + 2]; return x + (int)sizeof(a) + AA<L + 3>::v; }
int f3() { constexpr int k = 3; enum { L = [=] { return k * 2 + W; }(), M = [k = k + W](auto q) { return k + (int)q; }(1L) }; constexpr int x = L + M; int a[M + 2]; return x + (int)sizeof(a) + AA<M + 3>::v; }
int f4() { constexpr int k = 3; struct T { enum { L = [] { constexpr int j = 4; return j * W; }() }; int b : [] { return W / 2; }(); int d = [] { return W * 2; }(); static int g(int q = [] { return W * 3; }()) { return q; } }; constexpr int x = T::L + k; int a[T::L + k]; return x + (int)sizeof(a) + T::g() + T{}.d; }
template <class U> int f5(U u) { constexpr U k = 3; enum { L = [k] { return (int)k * 2 + W; }() }; constexpr int x = L + 1; int a[L + 2]; return x + (int)sizeof(a) + AA<L + 3>::v + (int)u; }
int f6() { constexpr int arr[3] = {W, W + 1, 2}; enum { L = arr[1] * 2, Q = sizeof(arr) + W }; constexpr const int* p = nullptr; constexpr int x = L + Q + (p == nullptr); int a[L + Q]; static constexpr int sa[2] = {W, 4}; constexpr const int* q = &sa[1]; constexpr int y = *q + W; enum { Z = *q + sa[0] }; constexpr int z = Z + 1; int b[Z + y]; return x + (int)sizeof(a) + (int)sizeof(b) + z; }
int main() { printf("%d %d %d %d %d %d %d\n", f1(), f2(), f3(), f4(), f5(1), f5(2L), f6()); }
