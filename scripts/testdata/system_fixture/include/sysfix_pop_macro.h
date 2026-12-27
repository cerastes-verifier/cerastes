/* The system fixture (record 0075 item 10 (l)): a system header that redefines a macro without `#undef` between `push_macro`
   and `pop_macro`, where the front end prints no warning (question 2014, the fork's 0045).  The compilers give back the pushed
   definition, 1; the front end before 0045 gave the redefinition, 2 */
#define SYSFIX_POP_N 1
#pragma push_macro("SYSFIX_POP_N")
#define SYSFIX_POP_N 2
#undef SYSFIX_POP_N
#pragma pop_macro("SYSFIX_POP_N")
