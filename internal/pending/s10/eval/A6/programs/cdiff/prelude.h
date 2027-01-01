#include <stddef.h>
#include <limits.h>
#include <stdint.h>
#include <wchar.h>
enum E0 { E0_A, E0_B };
enum ENEG { EN_A = -1, EN_B };
enum EBIG { EB_A = 0x80000000 };
enum EHUGE { EH_A = 0x100000000 };
struct SC { char c; };
struct SCI { char c; int i; };
struct SCL { char c; long l; };
struct SCLD { char c; long double d; };
struct SC128 { char c; __int128 x; };
struct SFAM { int n; char a[]; };
struct SBF { unsigned a : 3; int b : 3; unsigned long long c : 40; };
struct SBF2 { char c; int b : 1; };
struct SBF3 { int a : 1; long b : 1; char c; };
struct SE { struct {} e; int x; };
struct SAL { char a; _Alignas(16) char b; };
struct SPTR { char c; void *p; };
struct SBOOL { bool b; char c; };
struct SDBL { char c; double d; };
struct SLL { char c; long long d; };
union U1 { char c[5]; int i; };
typedef int fn_t(void);
