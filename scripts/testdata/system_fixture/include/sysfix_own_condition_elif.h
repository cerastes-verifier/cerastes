/* The system fixture (record 0011 item 4 (c) and (d), question 1714): a constant on an #elif line. GCC and Clang evaluate the line otherwise
   than the front end does, and SYSFIX_SYS is what it selects */
#if 0
#define SYSFIX_SYS 0
#elif -1 < 9223372036854775808
#define SYSFIX_SYS 1
#else
#define SYSFIX_SYS 0
#endif
