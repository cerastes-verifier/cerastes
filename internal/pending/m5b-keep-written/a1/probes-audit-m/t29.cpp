enum E { A = 1, B = 2 };
int f1(int n) { return n + _Generic(n, int: B, default: A); }
