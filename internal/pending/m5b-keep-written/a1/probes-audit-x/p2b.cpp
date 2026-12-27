template <const int& R> struct B { enum { e = R + 1 }; };
template <int N> struct A { enum { e = N + 1 }; };
int f() {
  static constexpr int s = 3;
  constexpr int y4 = B<s>::e + 400;
  constexpr int y2 = A<s + 1>::e + 200;
  return y4 + y2;
}
