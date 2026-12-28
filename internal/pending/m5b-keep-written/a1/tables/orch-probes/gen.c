enum E { A = 1, B = 2 };
int f(int n) { return n + _Generic(n, int: B, default: A); }
int g(int n) { return n + _Generic(n, int: 20, default: 10); }
