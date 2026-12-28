#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>
#include <wchar.h>
enum E { A = 1, B = 2 };
enum N { NA = -1, NB = 2 };
struct S { unsigned bf : 3; int sb : 5; unsigned long lb : 40; _Bool bb : 1; };
struct S s;
enum E e;
enum N en;
const int ci = 0;
int arr[3];
int v01 = _Generic(e, unsigned int: 10, int: 20, default: 30);
int v02 = _Generic(en, unsigned int: 10, int: 20, default: 30);
int v03 = _Generic(s.sb, int: 10, default: 30);
int v04 = _Generic(s.lb, unsigned long: 10, default: 30);
int v05 = _Generic(s.bb, _Bool: 10, default: 30);
int v06 = _Generic(ci, int: 10, const int: 20, default: 30);
int v07 = _Generic("abc", char *: 10, const char *: 20, default: 30);
int v08 = _Generic(arr, int *: 10, default: 30);
int v09 = _Generic((int64_t)0, long: 10, long long: 20, default: 30);
int v10 = _Generic((time_t)0, long: 10, long long: 20, default: 30);
int v11 = _Generic((wint_t)0, unsigned int: 10, int: 20, default: 30);
int v12 = _Generic((max_align_t *)0, default: (int)sizeof(max_align_t));
int v13 = _Generic((intmax_t)0, long: 10, long long: 20, default: 30);
int v14 = _Generic((int_fast16_t)0, long: 10, int: 20, short: 25, default: 30);
int v15 = _Generic(s.bf + 0, int: 10, unsigned int: 20, default: 30);
int v16 = _Generic(+s.lb, unsigned long: 10, int: 20, long: 25, default: 30);
int v17 = _Generic(s.bf, unsigned int: 10, default: 30);
int v18 = _Generic((char)0, char: 10, signed char: 20, default: 30);
int v19 = _Generic(u8'a', unsigned char: 10, char: 20, int: 25, default: 30);
int v20 = _Generic(sizeof 0, unsigned long: 10, unsigned long long: 20, default: 30);
int v21 = _Generic((ptrdiff_t)0, long: 10, long long: 20, int: 25, default: 30);
int v22 = _Generic(1.0f + 1, float: 10, double: 20, default: 30);
int v23 = _Generic(1 ? (void*)0 : (int*)0, void *: 10, int *: 20, default: 30);
int v24 = _Generic(1 ? 0 : (int*)0, void *: 10, int *: 20, default: 30);
int v25 = _Generic(L'a', int: 10, unsigned int: 20, default: 30);
int main(void)
{
    printf("%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", v01, v02, v03, v04, v05, v06, v07, v08, v09, v10, v11, v12, v13, v14, v15, v16, v17, v18, v19, v20, v21, v22, v23, v24, v25);
    return 0;
}
