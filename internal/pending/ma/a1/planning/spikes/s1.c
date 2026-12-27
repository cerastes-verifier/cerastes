#include <stdbool.h>
unsigned long long f_bswap(unsigned long long x) { return __builtin_bswap64(x); }
int f_ctz(unsigned x) { return __builtin_ctz(x); }
int f_ffs(int x) { return __builtin_ffs(x); }
int f_expect(int x) { if (__builtin_expect(!!(x), 1)) { return 1; } return 0; }
bool f_add(int a, int b, int *r) { return __builtin_add_overflow(a, b, r); }
bool f_adds(short a, unsigned long b, long long *r) { return __builtin_mul_overflow(a, b, r); }
int f_const(void) { return __builtin_ctz(8u); }
