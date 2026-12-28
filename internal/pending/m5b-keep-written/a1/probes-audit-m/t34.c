#include <stdio.h>
enum E { A = 1, B = 2 };
struct S { unsigned bf : 3; };
int f(struct S s) { return _Generic(s.bf, unsigned int: B, default: A); }
int main(void) { struct S s = { 0 }; printf("%d\n", f(s)); return 0; }
