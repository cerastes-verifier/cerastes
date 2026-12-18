/* (a) a macro of the program in the operand of a system header's own operator */
#if __has_include(PROGHDR)
#define PROBE_A 1
#else
#define PROBE_A 0
#endif
