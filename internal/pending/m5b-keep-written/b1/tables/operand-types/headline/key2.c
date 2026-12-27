struct S { int b1 : 1; int b3 : 3; int b16 : 16; long l33 : 33; unsigned long ul40 : 40; enum E_i { EI0 } be : 3; } s;
enum E_big { EB0, EBX = 0x100000000 };
int c, a; int *p; char cc[1];
int k_zero_is_const; const int k0 = 0;
_Alignas(32) int al32;
void f(void) {}
unsigned long long v06 = sizeof(*(c ? "abc" : p));
unsigned long long v07 = sizeof(*(c ? (int *)0 : "abc"));
