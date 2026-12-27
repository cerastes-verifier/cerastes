int f1(int x) { if (__builtin_expect(1, 1)) { return x; } return 0; }
int f2(int x) { if (__builtin_expect(!!(sizeof(long) == 8), 1)) { return x; } return 0; }
int f3(int x) { return __builtin_ffs(12); }
_Bool f4(int *r) { return __builtin_add_overflow(1, 2, r); }
