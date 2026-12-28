#define SYS_XSTR(x) #x
#define SYS_STR(x) SYS_XSTR(x)
#define SYS_DIAG(w) _Pragma(SYS_XSTR(GCC w))
#define SYS_TWO(a, b) _Pragma(#a) int b;
#define SYS_LATE(a) SYS_DIAG
#define SYS_PASTE(a, b) _Pragma(SYS_XSTR(GCC a ## b))
#define SYS_VA(...) _Pragma(SYS_XSTR(GCC __VA_ARGS__))
#define SYS_SINK(a) a
