/* The system fixture (record 0011 item 4 (c) and (d), question 1708 on a system line): the number of a constant macro's use
   is written in a list that the condition reaches, and pasted names open and close a call around the use, so that the
   constant macro's name is pasted on before it is expanded and the number arrives without its suffix. GCC and Clang
   evaluate the line otherwise than the front end does. SYSFIX_RAW_BRACKETS is what it selects */
#define SYSFIX_RAW_UL_C(c) c ## UL
#define SYSFIX_RAW_LEFT(a) SYSFIX_RAW_Q_ ## a
#define SYSFIX_RAW_LEFT2(a) SYSFIX_RAW_R_ ## a
#define SYSFIX_RAW_R_SYSFIX_RAW_UL_C(x) x
#define SYSFIX_RAW_Q_OPEN SYSFIX_RAW_LEFT2(
#define SYSFIX_RAW_Q_CLOSE )
#define SYSFIX_RAW_C1 (-1 < SYSFIX_RAW_LEFT(OPEN) SYSFIX_RAW_UL_C(9223372036854775808) SYSFIX_RAW_LEFT(CLOSE))
#if SYSFIX_RAW_C1
#define SYSFIX_RAW_BRACKETS 1
#else
#define SYSFIX_RAW_BRACKETS 0
#endif
