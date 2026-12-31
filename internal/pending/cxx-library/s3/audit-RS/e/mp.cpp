#define N [[no_unique_address]]
struct Sp { unsigned a : 2; unsigned b : 1; unsigned r : 8; unsigned short w; unsigned short p; char32_t f = ' '; };
struct Fm { Fm() {} private: Sp s; };
struct SpN { unsigned a : 2; unsigned b : 1; unsigned r : 8; unsigned short w; unsigned short p; char32_t f; };
struct FmN { FmN() {} SpN s; };
struct Fm3 { Fm3() {} unsigned short w; unsigned short p; char32_t f; };
struct Fm4 { Fm4() {} unsigned a : 3; unsigned short w; char32_t f; };
struct Fm5 { Fm5() {} unsigned a : 3; char32_t f; };
struct Fm6 { Fm6() {} int i; unsigned a : 3; };
struct Fm7 { Fm7() {} unsigned a : 3; };
struct Fm8 { Fm8() {} int i; char c; };
struct Fm9 { Fm9() {} int i; short s; char c; };
struct Mz { N Fm a; int i; }; struct MzN { N FmN a; int i; }; struct M3 { N Fm3 a; int i; }; struct M4 { N Fm4 a; int i; }; struct M5 { N Fm5 a; int i; }; struct M6 { N Fm6 a; int i; }; struct M7 { N Fm7 a; int i; };
struct C1 { char c; N Fm a; }; struct C3 { char c; N Fm3 a; }; struct C5 { char c; N Fm5 a; }; struct C8 { char c; N Fm8 a; }; struct C6 { char c; N Fm6 a; }; struct C9 { char c; N Fm9 a; };
struct I8 { N Fm8 a; int i; }; struct I9 { N Fm9 a; char i; }; struct B6 : Fm6 { int i; }; struct K6 { N Fm6 a; char i; };
#include <cstdio>
int main() {
printf("Sp %zu\n", sizeof(Sp));
printf("Fm %zu\n", sizeof(Fm));
printf("Fm3 %zu\n", sizeof(Fm3));
printf("Fm4 %zu\n", sizeof(Fm4));
printf("Fm5 %zu\n", sizeof(Fm5));
printf("Fm6 %zu\n", sizeof(Fm6));
printf("Fm7 %zu\n", sizeof(Fm7));
printf("Mz %zu\n", sizeof(Mz));
printf("MzN %zu\n", sizeof(MzN));
printf("M3 %zu\n", sizeof(M3));
printf("M4 %zu\n", sizeof(M4));
printf("M5 %zu\n", sizeof(M5));
printf("M6 %zu\n", sizeof(M6));
printf("M7 %zu\n", sizeof(M7));
printf("C1 %zu\n", sizeof(C1));
printf("C3 %zu\n", sizeof(C3));
printf("C5 %zu\n", sizeof(C5));
printf("C8 %zu\n", sizeof(C8));
printf("C6 %zu\n", sizeof(C6));
printf("C9 %zu\n", sizeof(C9));
printf("I8 %zu\n", sizeof(I8));
printf("I9 %zu\n", sizeof(I9));
printf("B6 %zu\n", sizeof(B6));
printf("K6 %zu\n", sizeof(K6));
}
