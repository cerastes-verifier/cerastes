/* The system fixture (record 0075 item 10 (l)): the program's macro reaches the operator through a system macro's parameter */
#define SYSFIX_HAS(x) __has_include(x)
#if SYSFIX_HAS(PROGHDR)
#define SYSFIX_PARAM 1
#else
#define SYSFIX_PARAM 0
#endif
