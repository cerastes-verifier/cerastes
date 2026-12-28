// audit question (5): a function's constant names a file-scope template argument that names a static constexpr local
enum { V = 5 };
enum { W = 2 * 8 };
template <int N> struct A { static constexpr int v = N; enum { e = N + 1 }; };
template <const int& R> struct B { enum { e = R + 1 }; static constexpr int v = R + 2; };
int f() {
  static constexpr int s = 3;
  constexpr int y1 = A<s + 1>::v + 100;
  constexpr int y2 = A<s + 1>::e + 200;
  constexpr int y3 = A<s + W>::v + 300;
  constexpr int y4 = B<s>::e + 400;
  constexpr int y5 = B<s>::v + 500;
  int a[B<s>::e + W + 600];
  switch (y1) { case B<s>::e + 700: return 1; case A<s + W>::e + 800: return 2; }
  return y1 + y2 + y3 + y4 + y5 + (int)sizeof(a) + A<B<s>::e + W>::v;
}
int main() { return f() == 0; }
