const int N = 0;
enum { E0 = 0, E1 };
enum En { A = 0 };
constexpr int f0() { return 0; }
struct S { int m; };
constexpr S cs{0};
constexpr int arr[2] = {0, 0};
#define T(n, expr) template<int V> struct X##n { int m; }; X##n<expr> x##n;
#define TU(n, expr) template<unsigned long V> struct X##n { int m; }; X##n<expr> x##n;
T(1, 0) T(2, (0)) T(3, (int)0) T(4, int(0)) T(5, int{0}) T(6, +0) T(7, -0) T(8, ~0) T(9, (1,0)) T(10, 0 && 0)
T(11, (1 ? 0 : 1)) T(12, (0 ?: 0)) T(13, __real 0) T(14, __imag 0) T(15, __extension__ 0) T(16, N) T(17, E0) T(18, E1) T(19, f0())
T(20, arr[0]) T(21, cs.m) T(22, S{0}.m) T(23, sizeof(int)) T(24, static_cast<int>(0)) T(25, __builtin_abs(0))
T(26, (int){0}) T(27, __builtin_expect(0,0)) T(28, 0 == 1) T(29, ((0))) T(30, __builtin_bit_cast(int, 0u))
TU(31, 3) TU(32, (int)3) TU(33, N) TU(34, -0)
T(35, 'a') T(36, true)
