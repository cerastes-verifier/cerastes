enum E { A = 1, B = 2 };
struct S { unsigned bf : 3; };
int f(struct S s) { return _Generic(s.bf, unsigned int: B, default: A); }
int g(struct S s) { return _Generic(s.bf + 0, int: B, default: A); }
