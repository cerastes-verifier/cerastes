/* The system fixture (record 0011 item 4 (c) and (d), question 1714): a macro of the program steers the #if line, and the constant stands behind it. GCC and Clang evaluate the line otherwise
   than the front end does, and SYSFIX_SYS is what it selects */
#if SYSFIX_CFG && -1 < 9223372036854775808
#define SYSFIX_SYS 1
#else
#define SYSFIX_SYS 0
#endif
