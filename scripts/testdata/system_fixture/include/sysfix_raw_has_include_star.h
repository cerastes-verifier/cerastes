/* The system fixture (record 0011 item 4 (c) and (d), how a system file is read): a slash and a star in the header name of
   a file query start no comment, so that the condition after that group is read. GCC and Clang evaluate that condition
   otherwise than the front end does. SYSFIX_RAW_STAR is what it selects */
#if __has_include/**/(<sys/*types.h>)
#endif
#if -1 < 9223372036854775808
#define SYSFIX_RAW_STAR 1
#else
#define SYSFIX_RAW_STAR 0
#endif
