#define N3 33
enum E { A = 44, B };
struct S { int x; bool b; };
int f(int n) {
  constexpr int a[4] = {11, 0, N3, 'c'};
  constexpr int x = 55;
  constexpr int y = (66);
  constexpr bool b = true;
  constexpr long l = 77;
  constexpr int z {};
  constexpr S s {88, false};
  int c[99] = {};
  switch (n) { case 111: return a[0]; }
  return 122 + x + y + l + z + b + s.x + c[0] + S{133, true}.x;
}
