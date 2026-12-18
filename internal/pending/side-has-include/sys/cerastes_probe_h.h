/* (h) Audit 1, issue 1: the operand a system macro that names a macro of the program, after the system header's own operator */
#define PROBE_SYS_ARGS (PROGHDR)
#if __has_include PROBE_SYS_ARGS
#define PROBE_H 1
#else
#define PROBE_H 0
#endif
