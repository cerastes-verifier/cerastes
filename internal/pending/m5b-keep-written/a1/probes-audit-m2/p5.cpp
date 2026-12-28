typedef __SIZE_TYPE__ size_t;
typedef const char *S;
S  a00 = "x00"; void f00() asm("x00");
S  a01 = "x01"; void f01() { asm("x01"); }
S  a02 = "memory"; int f02(int r) { asm("nop" : "+r"(r) : : "memory"); return r; } S b02 = "+r";
S  a03 = "hidden"; __attribute__((visibility("hidden"))) void f03();
S  a04 = "x04"; __attribute__((warning("x04"))) void f04();
S  a05 = "avx2"; __attribute__((target("avx2"))) void f05();
S  a06 = "x06"; __attribute__((annotate("x06"))) void f06();
S  a07 = "x07"; __attribute__((unavailable("x07"))) void f07();
S  a08 = "x08"; struct __attribute__((abi_tag("x08"))) T08 {};
S  a09 = "address"; __attribute__((no_sanitize("address"))) void f09();
S  a10 = "x10"; void f10(int n) __attribute__((diagnose_if(n == 77, "x10", "error"))); S b10 = "error";
S  a11 = "x11"; void f11(int n) __attribute__((enable_if(n == 77, "x11")));
S  a12 = "C"; extern "C" void f12();
S  a13 = "message(\"x13\")";
S  a14 = "GCC diagnostic push";
S  a15 = "initial-exec"; extern __thread int v15 __attribute__((tls_model("initial-exec")));
S  a16 = "x16"; enum { E16 [[deprecated("x16")]] };
S  a17 = "x17"; namespace [[deprecated("x17")]] N17 {}
template<size_t N> struct CT { char d[N]; constexpr CT(const char (&s)[N]) : d{} { for (size_t i = 0; i < N; ++i) d[i] = s[i]; } };
template<CT c> constexpr int operator""_t() { return sizeof(c.d); }
S  a21 = "x21"; int v21 = "x21"_t;
constexpr S operator""_s(const char *p, size_t) { return p; }
constexpr size_t operator""_n(const char *, size_t n) { return n; }
constexpr int operator""_r(const char *p) { return p[0]; }
constexpr int operator""_i(unsigned long long v) { return (int)v; }
constexpr int operator""_c(char c) { return c; }
constexpr int operator""_f(long double c) { return (int)c; }
constexpr const wchar_t *operator""_w(const wchar_t *p, size_t) { return p; }
constexpr const char8_t *operator""_w(const char8_t *p, size_t) { return p; }
S  a30 = "x30"; S v30 = "x30"_s;
S  a31 = "x31" "y31"; S v31 = "x31" "y31"_s;
S  a32 = "x32"; S v32 = "x" "32"_s;
S  a33 = R"(x33)"; S v33 = R"(x33)"_s;
const wchar_t *a34 = L"x34"; const wchar_t *v34 = L"x34"_w;
const char8_t *a35 = u8"x35"; const char8_t *v35 = u8"x35"_w;
S  a36 = "361"; int v36 = 361_r;
S  a37 = "x37"; size_t v37 = "x37"_n;
int v38 = 38_i; int v39 = 'c'_c; int v40 = 40.5_f;
S  a41 = ""; S v41 = ""_s;
S  a42 = "x42"; S v42 = ("x42"_s);
S  a43 = "x43"; S v43 = operator""_s("x43", 3);
int g(int n) { S p = "x44"_s; S q = "x44"; return p[0] + q[0] + (int)"x45"_n + (n ? "x46"_s : "x46")[0] + 47_i + 48_r; }
S  a49 = "x49"; static_assert(sizeof("x49") == 4, "x49");
S  a50 = "x50"; [[gnu::alias("x50")]] extern int v50; int x50;
S  a51 = "x51"; [[nodiscard("x51")]] int f51(); struct [[nodiscard("x52")]] T52 {}; S a52 = "x52";
S  a53 = "x53"; __attribute__((section("x53"))) int v53;
S  a54 = "x54"; __attribute__((availability(macos, unavailable, message="x54"))) void f54();
