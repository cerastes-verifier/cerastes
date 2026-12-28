[[deprecated("x")]] int f();
__attribute__((aligned(16))) char b[4];
int g(int y) { static_assert(sizeof(int) == 4, "w" "z"); return y; }
