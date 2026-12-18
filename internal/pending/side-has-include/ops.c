#define H(x) __has_##x
#if H(embed)("data.bin")
int e = 1;
#endif
#if H(include_next)("x.h")
int n = 1;
#endif
#define CAT(a, b) a##b
#if CAT(__has_, include)(<stdio.h>)
int s = 1;
#endif
#if 0
#elif H(include)("nope.h")
int z = 1;
#endif
int q = H(include)("ops.c");
