/* (g) Audit 1, issue 1: the system header's own operator, its operand a macro of the program that also supplies the `)` */
#if __has_include(PROGHDR)
#define PROBE_G 1
#else
#define PROBE_G 0
#endif
