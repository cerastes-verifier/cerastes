/* The system fixture (record 0075 item 10 (l)): the operand a system macro that names the program's macro, after the system header's own operator */
#define SYSFIX_ARGS (PROGHDR)
#if __has_include SYSFIX_ARGS
#define SYSFIX_ARGS_SEEN 1
#else
#define SYSFIX_ARGS_SEEN 0
#endif
