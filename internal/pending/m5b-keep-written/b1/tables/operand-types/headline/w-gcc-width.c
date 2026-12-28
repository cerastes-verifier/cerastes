struct S { unsigned long ul40 : 40; long l33 : 33; int b3 : 3; } s; int c;
unsigned long long a = (__typeof__(+s.ul40))-1;
unsigned long long b = (__typeof__(s.ul40 << c))-1;
unsigned long long d = sizeof(__typeof__(s.b3 = 0));
