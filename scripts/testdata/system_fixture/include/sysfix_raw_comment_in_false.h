/* The system fixture (record 0011 item 4 (c) and (d), how a system file is read): in the header name of the file query
   below, a slash and a star start no comment; the real comment behind it opens on the star and the slash that would seem to
   close one, so that the condition runs on to the next line. GCC and Clang evaluate it otherwise than the front end does.
   SYSFIX_RAW_COMMENT is what it selects */
#if __has_include/**/(<sys/*types.h>) */* c
*/ 1 || -1 < 9223372036854775808
#define SYSFIX_RAW_COMMENT 1
#else
#define SYSFIX_RAW_COMMENT 0
#endif
