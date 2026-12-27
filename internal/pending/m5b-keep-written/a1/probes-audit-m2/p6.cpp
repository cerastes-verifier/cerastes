__attribute__((section("a"))) extern int q; __attribute__((section("a"))) int q = 1;
[[deprecated("a")]] void f(); [[deprecated("a")]] void f(); [[deprecated("a")]] void f() {}
void h(int n) __attribute__((enable_if(n == 77, "x11"))); void h(int n) __attribute__((enable_if(n == 77, "x11"))); void h(int n) __attribute__((enable_if(n == 77, "x11"))) {}
int g() { h(77); return q; }
struct __attribute__((abi_tag("t"))) T; struct __attribute__((abi_tag("t"))) T {};
__attribute__((target("avx2"))) void k(); __attribute__((target("avx2"))) void k() {}
__attribute__((annotate("z"))) void m(); __attribute__((annotate("z"))) void m() {}
__attribute__((diagnose_if(1, "w", "warning"))) void d1(); __attribute__((diagnose_if(1, "w", "warning"))) void d1() {}
