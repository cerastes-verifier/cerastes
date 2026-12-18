/* (b) a macro of the program through a system macro's parameter */
#define PROBE_SYS_HAS(x) __has_include(x)
#if PROBE_SYS_HAS(PROGHDR)
#define PROBE_B 1
#else
#define PROBE_B 0
#endif
