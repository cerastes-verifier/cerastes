#define H(x) __has_##x
#if H(include)("lit_has_include_pasted.h")
#define HAVE_BIN 1
#else
#define HAVE_BIN 0
#endif
