// expect: rejected cerastes-ambiguous_source_text @ L21
// expect: rejected cerastes-ambiguous_source_text @ L26
// expect: rejected cerastes-ambiguous_source_text @ L31
// expect: rejected cerastes-ambiguous_source_text @ L36
// expect: rejected cerastes-ambiguous_source_text @ L41
// expect: rejected cerastes-ambiguous_source_text @ L46
// expect: rejected cerastes-ambiguous_source_text @ L51
// expect: rejected cerastes-ambiguous_source_text @ L56
// expect: rejected cerastes-ambiguous_source_text @ L61
// expect: rejected cerastes-ambiguous_source_text @ L66
// expect: rejected cerastes-ambiguous_source_text @ L71
// expect: rejected cerastes-ambiguous_source_text @ L76
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) the macro that the list uses is no known constant macro: it pastes written text onto the left of its parameter; it reaches a macro that pastes two parameters; one of its two definitions pastes on the left, or nothing; it is not function-like (an object-like macro that stands for one); it uses another macro; something follows the suffix (an operator, or a function-like macro's name that takes the line's next parenthesis as its argument); it has two parameters (no use `M(n)` of such a macro is a program, so this one has two arguments); it is variadic; what it pastes on is no suffix (digits, or `lL`). Each condition but the last is true in all three preprocessors (fail closed); GCC and Clang refuse `5lL`, which the front end takes without a word. A constant macro of the program is not pinned here: such a list is refused first as `program_macro_in_system_file`
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error at each marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#if SYSFIX_LEFT == 0  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if SYSFIX_VIA_GLUE == 5  // <- here
#define SEEN_B 1
#else
#define SEEN_B 0
#endif
#if SYSFIX_SWAPPED == 5  // <- here
#define SEEN_C 1
#else
#define SEEN_C 0
#endif
#if SYSFIX_MIXED == 5  // <- here
#define SEEN_D 1
#else
#define SEEN_D 0
#endif
#if SYSFIX_VIA_ALIAS == 5  // <- here
#define SEEN_E 1
#else
#define SEEN_E 0
#endif
#if SYSFIX_WRAP == 5  // <- here
#define SEEN_F 1
#else
#define SEEN_F 0
#endif
#if SYSFIX_PLUS == 5  // <- here
#define SEEN_G 1
#else
#define SEEN_G 0
#endif
#if SYSFIX_TRAIL(+0) == 5  // <- here
#define SEEN_H 1
#else
#define SEEN_H 0
#endif
#if SYSFIX_PAIR == 5  // <- here
#define SEEN_I 1
#else
#define SEEN_I 0
#endif
#if SYSFIX_VA == 5  // <- here
#define SEEN_J 1
#else
#define SEEN_J 0
#endif
#if SYSFIX_DIGIT == 50  // <- here
#define SEEN_K 1
#else
#define SEEN_K 0
#endif
#if SYSFIX_CASE == 5  // <- here
#define SEEN_L 1
#else
#define SEEN_L 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 12)
{
  return SEEN_A + SEEN_B + SEEN_C + SEEN_D + SEEN_E + SEEN_F + SEEN_G + SEEN_H + SEEN_I + SEEN_J + SEEN_K + SEEN_L;
}
