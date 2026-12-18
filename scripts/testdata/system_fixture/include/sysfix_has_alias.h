/* The system fixture (record 0075 item 10 (l)): the operator's name from a system macro, its operand (the program's macro) from the line */
#define SYSFIX_ALIAS __has_include
#if SYSFIX_ALIAS(PROGHDR)
#define SYSFIX_ALIASED 1
#else
#define SYSFIX_ALIASED 0
#endif
