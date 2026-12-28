enum { V = 5 };
int f() {
  constexpr int x = V + 1;
  return x;
}
