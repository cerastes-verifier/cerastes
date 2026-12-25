/* The system fixture (record 0011 item 4 (d) and (f), questions 1703, 1706, 1707 and 1708): the shapes of Apple's
   <stdint.h> and their neighbours, under names of the fixture's own, so that they are tried on every platform */

/* the constant macros: one pastes a suffix on, one has its list in parentheses (Apple's UINTMAX_C and INTMAX_C) */
#define SYSFIX_UMAX_C(v) v ## ULL
#define SYSFIX_IMAX_C(v) (v ## L)
#define SYSFIX_U_C(v) v ## u
#define SYSFIX_LLU_C(v) (v ## llu)
/* two definitions, each of the shape */
#define SYSFIX_TWODEF_C(v) (v ## L)
#undef SYSFIX_TWODEF_C
#define SYSFIX_TWODEF_C(v) v ## UL

/* accepted: the whole list is one use of a constant macro with one plain number */
#define SYSFIX_UMAX SYSFIX_UMAX_C(18446744073709551615)
#define SYSFIX_IMAX SYSFIX_IMAX_C(9223372036854775807)
#define SYSFIX_SEVEN SYSFIX_UMAX_C(7)
#define SYSFIX_SIGNED_SEVEN SYSFIX_IMAX_C(7)
/* accepted: a number from 2^63 with an unsigned suffix */
#define SYSFIX_U63 SYSFIX_U_C(9223372036854775808)
#define SYSFIX_LLU SYSFIX_LLU_C(3)
#define SYSFIX_TWODEF SYSFIX_TWODEF_C(4)
/* accepted: the tokens count, not the text; a hexadecimal number is one plain number */
#define SYSFIX_HEX SYSFIX_IMAX_C ( /* spaces and a comment */ 0x1F )
/* accepted: two definitions, each of one of the shapes */
#define SYSFIX_BOTH (SYSFIX_IMAX_C(1))
#undef SYSFIX_BOTH
#define SYSFIX_BOTH SYSFIX_IMAX_C(2)
/* accepted (question 1707): a chain, of one link, of two, and one that ends in a list in parentheses as a whole that
   reaches a paste inside (Apple's PTRDIFF_MAX and INTMAX_MIN) */
#define SYSFIX_PD_MAX SYSFIX_IMAX
#define SYSFIX_PD_TWICE SYSFIX_PD_MAX
#define SYSFIX_IMIN (-SYSFIX_IMAX-1)
#define SYSFIX_PD_MIN SYSFIX_IMIN
/* accepted: the constant macro pastes nothing, so rule (f) says nothing */
#define SYSFIX_ID_C(v) v
#define SYSFIX_PLAIN SYSFIX_ID_C(7)
/* accepted: the parenthesized shape around a constant macro that pastes an unsigned suffix, from 2^63 (glibc's
   UINT64_MAX) */
#define SYSFIX_UL_C(c) c ## UL
#define SYSFIX_UL_PAREN (SYSFIX_UL_C(18446744073709551615))
/* accepted (question 1708): the number stays uncounted where only grouping parentheses and a sign stand around the use */
#define SYSFIX_UL_GROUPED ((SYSFIX_UL_C(18446744073709551615)))
#define SYSFIX_UL_SIGNED (+SYSFIX_UL_C(18446744073709551615))

/* refused: something before the use (a sign) */
#define SYSFIX_SIGN_BEFORE -SYSFIX_IMAX_C(5)
/* refused: something after the use */
#define SYSFIX_TEXT_AFTER SYSFIX_IMAX_C(5) + 1
/* refused: two uses */
#define SYSFIX_TWO_USES SYSFIX_IMAX_C(5) + SYSFIX_IMAX_C(6)
/* refused: a name with two definitions, of which the first is of no shape */
#define SYSFIX_TWICE -SYSFIX_IMAX_C(1)
#undef SYSFIX_TWICE
#define SYSFIX_TWICE SYSFIX_IMAX_C(5)

/* refused: the argument is a name */
#define SYSFIX_ARG_NAME SYSFIX_IMAX_C(n)
/* refused: the argument is two numbers and an operator */
#define SYSFIX_ARG_SUM SYSFIX_IMAX_C(1+1)
/* refused: the argument is a number with a digit separator */
#define SYSFIX_ARG_SEPARATOR SYSFIX_IMAX_C(1'000)
/* refused: a signed suffix on a number from 2^63 (rule (d) would report the pasted constant) */
#define SYSFIX_SIGNED_ALL SYSFIX_IMAX_C(18446744073709551615)
#define SYSFIX_SIGNED_2_63 SYSFIX_IMAX_C(9223372036854775808)

/* refused: the constant macro pastes written text onto the LEFT of its parameter */
#define SYSFIX_LEFT_C(v) u ## v
#define SYSFIX_LEFT SYSFIX_LEFT_C(5)
/* refused: the constant macro reaches one that pastes two parameters */
#define SYSFIX_GLUE(a, b) a ## b
#define SYSFIX_VIA_GLUE_C(v) SYSFIX_GLUE(v, L)
#define SYSFIX_VIA_GLUE SYSFIX_VIA_GLUE_C(5)
/* refused: the constant macro has two definitions, one of which pastes written text onto the left of its parameter */
#define SYSFIX_SWAPPED_C(v) u ## v
#undef SYSFIX_SWAPPED_C
#define SYSFIX_SWAPPED_C(v) v ## L
#define SYSFIX_SWAPPED SYSFIX_SWAPPED_C(5)
/* refused: the constant macro has two definitions, one of which pastes nothing */
#define SYSFIX_MIXED_C(v) (v)
#undef SYSFIX_MIXED_C
#define SYSFIX_MIXED_C(v) v ## L
#define SYSFIX_MIXED SYSFIX_MIXED_C(5)
/* refused: the name before the parenthesis is not a function-like macro (it stands for one) */
#define SYSFIX_ALIAS_C SYSFIX_IMAX_C
#define SYSFIX_VIA_ALIAS SYSFIX_ALIAS_C(5)
/* refused: the constant macro uses another macro */
#define SYSFIX_WRAP_C(v) SYSFIX_IMAX_C(v)
#define SYSFIX_WRAP SYSFIX_WRAP_C(5)
/* refused: something after the suffix, an operator or a function-like macro's name that takes what follows as its
   argument */
#define SYSFIX_PLUS_C(v) v ## L + 0
#define SYSFIX_PLUS SYSFIX_PLUS_C(5)
#define SYSFIX_TAKES(x) x
#define SYSFIX_TRAIL_C(v) v ## L SYSFIX_TAKES
#define SYSFIX_TRAIL SYSFIX_TRAIL_C(5)
/* refused: the constant macro has two parameters */
#define SYSFIX_PAIR_C(a, b) a ## L
#define SYSFIX_PAIR SYSFIX_PAIR_C(5, 6)
/* refused: the constant macro is variadic */
#define SYSFIX_VA_C(v, ...) v ## L
#define SYSFIX_VA SYSFIX_VA_C(5)
/* refused: what is pasted on is no suffix */
#define SYSFIX_DIGIT_C(v) v ## 0
#define SYSFIX_DIGIT SYSFIX_DIGIT_C(5)
/* refused: the letters are no suffix (GCC and Clang refuse `5lL`; the front end takes it without a word) */
#define SYSFIX_CASE_C(v) v ## lL
#define SYSFIX_CASE SYSFIX_CASE_C(5)

/* refused: a chain that ends in a list of no shape */
#define SYSFIX_CHAIN_BAD SYSFIX_SIGN_BEFORE
/* refused: a chain that comes back to a name it has passed, while a paste is reached through a definition since
   removed */
#define SYSFIX_LOOP_A SYSFIX_LOOP_B
#define SYSFIX_LOOP_B SYSFIX_IMAX
#undef SYSFIX_LOOP_B
#define SYSFIX_LOOP_B SYSFIX_LOOP_A

/* question 1708: a system list's constant of rule (d) that no known constant macro takes: bare, in parentheses, in
   parentheses around a signed suffix pasted on, one of two arguments, inside a larger argument */
#define SYSFIX_BIG 9223372036854775808
#define SYSFIX_BIG_PAREN (9223372036854775808)
#define SYSFIX_SL_C(c) c ## L
#define SYSFIX_BIG_PASTED (SYSFIX_SL_C(18446744073709551615))
#define SYSFIX_SECOND(a, b) b
#define SYSFIX_BIG_SECOND SYSFIX_SECOND(0, 9223372036854775808)
#define SYSFIX_ID2(x) x
#define SYSFIX_BIG_INNER SYSFIX_ID2(0 | 9223372036854775808)

/* question 1708: the number of a use that not every expansion reads as that use is counted. A paste of the macro around
   the use takes the constant macro's name before it is expanded, and the number arrives without its suffix */
#define SYSFIX_APART_LEFT(a) SYSFIX_Q_ ## a
#define SYSFIX_Q_SYSFIX_UL_C(x) x
#define SYSFIX_APART (-1 < SYSFIX_APART_LEFT(SYSFIX_UL_C(9223372036854775808)))
/* the name in the use is an operand of a `##` written in the list itself: the same */
#define SYSFIX_PASTED_USE (-1 < SYSFIX_Q_ ## SYSFIX_UL_C(9223372036854775808))
/* the name in the use is a parameter of the list's macro: what is passed for it decides what the number gets */
#define SYSFIX_SHADOW(SYSFIX_UL_C) (-1 < SYSFIX_UL_C(9223372036854775808))
#define SYSFIX_SHADOWED (SYSFIX_SHADOW(SYSFIX_ID2))
/* the use is the argument of a macro that only passes it on: harmless, and counted all the same (fail closed) */
#define SYSFIX_PASSED (0 < SYSFIX_ID2(SYSFIX_UL_C(9223372036854775808)))
/* the call of the pasting macro has its parentheses in no list's own text: they come from two macros, and the list of the
   first is not balanced */
#define SYSFIX_LP SYSFIX_APART_LEFT(
#define SYSFIX_RP )
#define SYSFIX_SPLIT (-1 < SYSFIX_LP SYSFIX_UL_C(9223372036854775808) SYSFIX_RP)
/* the same where no other macro pastes: the call is of a macro that only passes its argument on, so that only the balance
   of the lists refuses it (fail closed: GCC and Clang take it true, with the suffix) */
#define SYSFIX_LP_PASSED SYSFIX_ID2(
#define SYSFIX_SPLIT_PASSED (0 < SYSFIX_LP_PASSED SYSFIX_UL_C(9223372036854775808) SYSFIX_RP)

/* accepted: two checked uses in one list in parentheses (every use of a pasting macro's name is `M(n)`) */
#define SYSFIX_PAREN_TWO (SYSFIX_IMAX_C(5) + SYSFIX_IMAX_C(6))

/* question 1713, a condition reaches a paste only as a checked `n ## S`. Refused, each in a list in parentheses: a paste
   onto the left of the parameter, something after the suffix, a use that another macro passes on, a constant macro that
   only wraps another, an argument that is two numbers and an operator, a number with a suffix of its own */
#define SYSFIX_PAREN_LEFT (SYSFIX_LEFT_C(5))
#define SYSFIX_PAREN_PLUS (SYSFIX_PLUS_C(5))
#define SYSFIX_PAREN_PASSED (SYSFIX_ID2(SYSFIX_IMAX_C(5)))
#define SYSFIX_PAREN_WRAP (SYSFIX_WRAP_C(5))
#define SYSFIX_PAREN_SUM (SYSFIX_IMAX_C(1+1))
#define SYSFIX_PAREN_SUFFIXED (SYSFIX_IMAX_C(5u))

/* question 1713: a paste forms the number (digits pasted on by a macro, or written in the list) */
#define SYSFIX_EIGHT_C(v) v ## 8
#define SYSFIX_PASTED_NUMBER (SYSFIX_EIGHT_C(922337203685477580))
#define SYSFIX_WRITTEN_NUMBER (922337203685477580 ## 8)
/* a paste forms the name of the macro that holds the number: through a macro, written in the list, and through a
   constant macro of the accepted shape whose argument is a name */
#define SYSFIX_Q_NUMBER 9223372036854775808
#define SYSFIX_PASTED_NAME (SYSFIX_APART_LEFT(NUMBER))
#define SYSFIX_WRITTEN_NAME (SYSFIX_Q_ ## NUMBER)
#define SYSFIX_XUL 9223372036854775808
#define SYSFIX_NAME_ARGUMENT (SYSFIX_UL_C(SYSFIX_X))
/* pastes form the names of two lists that open and close a call around a constant's use */
#define SYSFIX_APART_LEFT2(a) SYSFIX_R_ ## a
#define SYSFIX_R_SYSFIX_UL_C(x) x
#define SYSFIX_Q_OPEN SYSFIX_APART_LEFT2(
#define SYSFIX_Q_CLOSE )
#define SYSFIX_PASTED_BRACKETS (-1 < SYSFIX_APART_LEFT(OPEN) SYSFIX_UL_C(9223372036854775808) SYSFIX_APART_LEFT(CLOSE))
/* a constant macro written on the program's line that ends in a function-like name, which pastes the number's name */
#define SYSFIX_TAIL(a) a ## _HID
#define SYSFIX_MK(c) SYSFIX_TAIL
#define SYSFIX_DIGITS_HID 9223372036854775808
/* the suffix `wb` (C only) on a hexadecimal number from 2^63 */
#define SYSFIX_WB_C(c) c ## wb
#define SYSFIX_WB (SYSFIX_WB_C(0x8000000000000000))
/* a paste forms the name of a list that holds a `defined` in a macro's argument (rule (h)) */
#define SYSFIX_E(x) x
#define SYSFIX_Q_DEF SYSFIX_E(defined(SYSFIX_API))
#define SYSFIX_HIDDEN_DEFINED (SYSFIX_APART_LEFT(DEF))
/* a chain to a list whose paste forms the number, the name, or the brackets */
#define SYSFIX_CHAIN_TO_NUMBER SYSFIX_PASTED_NUMBER
#define SYSFIX_CHAIN_TO_NAME SYSFIX_PASTED_NAME
#define SYSFIX_CHAIN_TO_BRACKETS SYSFIX_PASTED_BRACKETS
