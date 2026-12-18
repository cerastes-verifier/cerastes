/* (f) Audit 1, issue 2: the operator's name from a system macro, its operand (a macro of the program) from the line */
#define PROBE_SYS_ALIAS __has_include
#if PROBE_SYS_ALIAS(PROGHDR)
#define PROBE_F 1
#else
#define PROBE_F 0
#endif
