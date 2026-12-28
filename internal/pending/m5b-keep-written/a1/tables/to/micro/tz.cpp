struct S { S() = default; int v; };
int f() { S s {}; return s.v; }
int g() { int x = int(); return x; }
