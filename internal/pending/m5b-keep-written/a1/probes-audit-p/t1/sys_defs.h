#define SYS_XSTR(x) #x
#define SYS_STR(x) SYS_XSTR(x)
#define SYS_DIAG(w) _Pragma(SYS_XSTR(GCC w))
#define SYS_RAW(w) _Pragma(#w)
#define SYS_OP _Pragma
#define SYS_LPSTR(w) (SYS_XSTR(GCC w))
#define SYS_NAME SYS_DIAG
#define SYS_LP (
