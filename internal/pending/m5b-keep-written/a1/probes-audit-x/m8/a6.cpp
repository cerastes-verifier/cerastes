enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
int f6() { constexpr int arr[3] = {W, W + 1, 2}; enum { L = arr[1] * 2, Q = sizeof(arr) + W }; constexpr const int* p = nullptr; constexpr int x = L + Q + (p == nullptr); int a[L + Q]; static constexpr int sa[2] = {W, 4}; constexpr const int* q = &sa[1]; constexpr int y = *q + W; enum { Z = *q + sa[0] }; constexpr int z = Z + 1; int b[Z + y]; return x + (int)sizeof(a) + (int)sizeof(b) + z; }
