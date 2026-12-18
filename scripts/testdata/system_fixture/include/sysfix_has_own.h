/* The system fixture (record 0075 item 10 (l)): a system header's own evaluations, accepted: written, through its own macro, its own macro in
   the operand, and after a macro the program defines that stands before the operator on the line */
#define SYSFIX_OWN_HAS(x) __has_include(x)
#define SYSFIX_OWN_HEADER <stddef.h>
#if __has_include(<stddef.h>) && SYSFIX_OWN_HAS(<stddef.h>) && __has_include(SYSFIX_OWN_HEADER)
#define SYSFIX_OWN 1
#else
#define SYSFIX_OWN 0
#endif
#if PROGFLAG && __has_include(<stddef.h>)
#define SYSFIX_OWN_FLAG 1
#else
#define SYSFIX_OWN_FLAG 0
#endif
