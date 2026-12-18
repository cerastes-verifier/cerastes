/* The system fixture (record 0075 item 10 (l)): a system header's own `__has_include` whose operand is a macro the program defines */
#if __has_include(PROGHDR)
#define SYSFIX_OPERAND 1
#else
#define SYSFIX_OPERAND 0
#endif
