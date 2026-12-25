/* The system fixture (record 0011 item 4 (c) and (d), how a system file is read), for C++ only: a raw string literal
   carries the condition below over the end of its line. GCC and Clang evaluate it otherwise than the front end does.
   SYSFIX_RAW_STRING is what it selects */
#define SYSFIX_RAW_DROP(x)
#if !__has_include/**/(<sys//types.h>) SYSFIX_RAW_DROP(R"(
)") || -1 < 9223372036854775808
#define SYSFIX_RAW_STRING 1
#else
#define SYSFIX_RAW_STRING 0
#endif
