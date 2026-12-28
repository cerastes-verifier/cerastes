enum E { A = 1, B = 2 };
typedef __SIZE_TYPE__ size_type;
int f1(int n) { return n + _Generic((size_type)0, unsigned long: B, default: A); }
int f2(int n) { return n + _Generic((size_type)0, unsigned long: 20, default: 10); }
int f3(int n) { int a[4] = { 0 }; return a[_Generic((size_type)0, unsigned long: B, default: A)] + n; }
int f4(int n) { return n * (_Generic((char (*)[sizeof(long) - 6])0, char (*)[1]: A, default: B)); }
void use(int);
void f5(void) { use(_Generic((size_type)0, unsigned long: B, default: A)); }
int f6(int n) { return n + __builtin_choose_expr(sizeof(long) == 8, B, A); }
int f7(int n) { return n + (sizeof(long) == 8 ? B : A); }
int f8(int n) { return n + __extension__ B; }
