#if __has_include(PROGHDR)
#define SYS_GOT 1
#else
#define SYS_GOT 0
#endif
#define SYS_HAS(x) __has_include(x)
#if SYS_HAS(PROGHDR)
#define SYS_GOT2 1
#endif
#if CFG
#define SYS_GOT3 1
#endif
