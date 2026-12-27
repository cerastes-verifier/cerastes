/* The system fixture (record 0011 item 4 (c) and (d), how a system file is read): two slashes in the header name of a file
   query are no comment, and the constant that follows them on the condition line is read. GCC and Clang evaluate the line
   otherwise than the front end does. SYSFIX_RAW_SLASHES is what it selects */
#if __has_include/**/(<sys//types.h>) && -1 < 9223372036854775808
#define SYSFIX_RAW_SLASHES 1
#else
#define SYSFIX_RAW_SLASHES 0
#endif
