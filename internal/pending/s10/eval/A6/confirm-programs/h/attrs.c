#include <cerastes.h>
int a1(int x) __attribute__((const));
int a2(int x) __attribute__((pure));
[[gnu::always_inline]] static inline int a3(int x) { return x; }
int a4(int *p) __attribute__((nonnull));
typedef int a5 __attribute__((mode(QI)));
typedef int a6 __attribute__((aligned(16)));
typedef int a7 __attribute__((may_alias));
typedef int a8 __attribute__((vector_size(16)));
__attribute__((optimize("wrapv"))) int a9(int x) { return x; }
__attribute__((no_sanitize("undefined"))) int a10(int x) { return x; }
__attribute__((returns_nonnull)) int *a11(int *p);
__attribute__((malloc)) int *a12(int n);
__attribute__((warn_unused_result)) int a13(int n);
__attribute__((unused)) static int a14(int n) { return n; }
__attribute__((cold)) int a15(int n);
__attribute__((noinline)) int a16(int n) { return n; }
__attribute__((flatten)) int a17(int n) { return n; }
__attribute__((returns_twice)) int a18(int n);
__attribute__((visibility("hidden"))) int a19(int n);
__attribute__((section("__TEXT,x"))) int a20(int n);
__attribute__((deprecated)) int a21(int n);
__attribute__((format(printf, 1, 2))) int a22(const char *f, ...);
struct a23 { char c; int v; } __attribute__((packed));
struct __attribute__((aligned)) a24 { char c; };
int main(void) { __attribute__((cleanup(a4))) int a25 = 0; return 0; }
