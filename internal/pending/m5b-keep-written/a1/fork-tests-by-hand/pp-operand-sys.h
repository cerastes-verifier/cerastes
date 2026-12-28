#pragma GCC system_header
#define SYS_OP "push_macro(\"s1\")"
#define SYS_PR _Pragma("push_macro(\"s2\")")
#define SYS_ARG(x) _Pragma(x)
#define SYS_STRARG(x) _Pragma(#x)
#define SYS_STR(x) #x
#define SYS_MID(w) _Pragma(SYS_STR(push_macro(w)))
#define SYS_PASTE(x) _Pragma(L ## x)
