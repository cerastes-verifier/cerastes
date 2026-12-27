/* The system fixture (record 0011 item 4 (c) and (d), question 1714): a u character constant (rule (c)) on an #if line. GCC and Clang evaluate the line otherwise
   than the front end does, and SYSFIX_SYS is what it selects */
#if u'a' - 98 > 0
#define SYSFIX_SYS 1
#else
#define SYSFIX_SYS 0
#endif
