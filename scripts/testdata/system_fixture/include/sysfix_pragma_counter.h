/* The system fixture (record 0075 item 10 (l)): a system macro's `_Pragma` whose operand, stringized by macros of the header, expands `__COUNTER__`, a macro that no file defines (record 0084 C5) */
#define SF_STR2(x) #x
#define SF_STR(x) SF_STR2(x)
#define SF_COUNTED() _Pragma(SF_STR(GCC diagnostic ignored "-Wunused-variable" __COUNTER__))
SF_COUNTED()
