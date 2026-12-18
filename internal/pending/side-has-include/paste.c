#define H(x) __has_##x
#if H(include)("paste.c")
int a = 1;
#else
int a = 2;
#endif
#define W __has_include("nope.h")
#if W
int b = 1;
#endif
#if __has_include("paste.c")
int c = 1;
#endif
