enum { W = 2 * 8 };
int f() {
  constexpr int x = W + 1;
  return x;
}
