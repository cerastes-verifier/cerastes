/* The system fixture (record 0011 item 4 (c) and (d), question 1714): the #if line reaches a macro that holds the constant. GCC and Clang evaluate the line otherwise
   than the front end does, and SYSFIX_SYS is what it selects */
#include <sysfix_stdint_shapes.h>
#if -1 < SYSFIX_BIG
#define SYSFIX_SYS 1
#else
#define SYSFIX_SYS 0
#endif
