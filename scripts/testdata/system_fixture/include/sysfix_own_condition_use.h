/* The system fixture (record 0011 item 4 (c) and (d), question 1714): a number from 2^63 written on an #if line itself, as the
   number of a use of a known constant macro. The allowance of question 1708 is for a list's number: a line has none */
#define SYSFIX_OC_UL_C(c) c ## UL
#if SYSFIX_OC_UL_C(18446744073709551615) > 0
#define SYSFIX_SYS 1
#else
#define SYSFIX_SYS 0
#endif
