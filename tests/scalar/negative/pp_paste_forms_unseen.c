// expect: rejected cerastes-ambiguous_source_text @ L22
// expect: rejected cerastes-ambiguous_source_text @ L27
// expect: rejected cerastes-ambiguous_source_text @ L32
// expect: rejected cerastes-ambiguous_source_text @ L37
// expect: rejected cerastes-ambiguous_source_text @ L42
// expect: rejected cerastes-ambiguous_source_text @ L47
// expect: rejected cerastes-ambiguous_source_text @ L52
// expect: rejected cerastes-ambiguous_source_text @ L57
// expect: rejected cerastes-ambiguous_source_text @ L62
// expect: rejected cerastes-ambiguous_source_text @ L67
// expect: rejected cerastes-ambiguous_source_text @ L72
// expect: rejected cerastes-ambiguous_source_text @ L77
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) question 1713: a paste inside a system macro forms what no rule reads by the names written, and each condition takes another branch in GCC and Clang than the front end took without a word (cerastes verified the true branch of each). In the order of the lines: the number is formed by pasting digits on, in a list, by a `##` written in the list, and on the program's own line; the name of the macro that holds the number is formed (by a pasting macro, by a `##` in the list, and by a constant macro of the accepted shape whose argument is a name); two pasted names open and close a call around a constant's use; a macro on the program's line ends in a function-like name that pastes the number's name; a pasted name hides a `defined` in a macro's argument (the program's `SYSFIX_API` is defined); and a chain to each of the first three kinds of list
// Pre-registered from record 0011 item 4 (f) as narrowed by question 1713, before the build with the narrowed rule exists: one error at each marked line.
#include <cerastes.h>
#define SYSFIX_API extern
#include <sysfix_stdint_shapes.h>

#if -1 < SYSFIX_PASTED_NUMBER  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if -1 < SYSFIX_WRITTEN_NUMBER  // <- here
#define SEEN_B 1
#else
#define SEEN_B 0
#endif
#if -1 < SYSFIX_EIGHT_C(922337203685477580)  // <- here
#define SEEN_C 1
#else
#define SEEN_C 0
#endif
#if -1 < SYSFIX_PASTED_NAME  // <- here
#define SEEN_D 1
#else
#define SEEN_D 0
#endif
#if -1 < SYSFIX_WRITTEN_NAME  // <- here
#define SEEN_E 1
#else
#define SEEN_E 0
#endif
#if -1 < SYSFIX_NAME_ARGUMENT  // <- here
#define SEEN_F 1
#else
#define SEEN_F 0
#endif
#if SYSFIX_PASTED_BRACKETS  // <- here
#define SEEN_G 1
#else
#define SEEN_G 0
#endif
#if -1 < SYSFIX_MK(5)(SYSFIX_DIGITS)  // <- here
#define SEEN_H 1
#else
#define SEEN_H 0
#endif
#if SYSFIX_HIDDEN_DEFINED  // <- here
#define SEEN_I 1
#else
#define SEEN_I 0
#endif
#if -1 < SYSFIX_CHAIN_TO_NUMBER  // <- here
#define SEEN_J 1
#else
#define SEEN_J 0
#endif
#if -1 < SYSFIX_CHAIN_TO_NAME  // <- here
#define SEEN_K 1
#else
#define SEEN_K 0
#endif
#if SYSFIX_CHAIN_TO_BRACKETS  // <- here
#define SEEN_L 1
#else
#define SEEN_L 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 12)
{
  return SEEN_A + SEEN_B + SEEN_C + SEEN_D + SEEN_E + SEEN_F + SEEN_G + SEEN_H + SEEN_I + SEEN_J + SEEN_K + SEEN_L;
}
