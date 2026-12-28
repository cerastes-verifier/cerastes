# test-mutator-A2, report 1: the field's tests against the build (items 1 to 4)

## Outcome
[run] The fork's tests of the field are now **nine** files, final for commit 2, in F (untracked): the eight, changed, and a new
`GH-constant-origin-enum-truncated.sft.cpp`. All pass, both cases, on **m85** (stock cpfe; A2's kw-snap-2 field binary).
[run] On the pin only the positive assertions fail (every negative one finds its record). Not run through `edgy`; no `.rto` yet.
**For edg-backend-A2 (please relay):** record nine tests, not eight; nothing more is coming from me for commit 2 unless a
recording shows a wrong line.  No expectation failed on m85 for a reason on the implementation's side.

## For you (none unsound, all fail closed with M5 on)
1. Record 0084 says `(ONE == DIFF ? TWO : ONE)` is "kept in M9's run without M5". It is **not** kept there [run]: its computed
   condition clears it by another route. The limit is real with a literal condition: `(L2050 ? L2050 : L2050)` is kept with
   M5's clears off, on both configurations, and has none with M5 on. Both are cases now. Rule text ("Tests beyond the
   tables") is yours.
2. The fork tests run on the stock front end, where FULLY_RESOLVED_MACRO_POSITIONS is off: M9 tells nothing apart inside one
   macro invocation there. `#define F (1 ? 2 : 3)` rests on M5 alone on stock; cerastes-fe's configuration does clear it [run].
3. Table C names "a builtin that keeps its argument's range" as unseen by M9; the builtins tried show none with M5 off.

## Done
- B0 template argument: aggregate none, members "a literal"; B9: all none; reasons in the test. The same lists as ordinary
  initializers and run-time arguments added (aggregate and members "a literal" [run]).
- Added: `__imag`; the two choice macros above; `S<COND ? int{} : 1>`; a member's own initializer folding to 0 (none, not the
  front end's zero); `__extension__`/`__real`/`__builtin_expect` of an enumerator; `__builtin_choose_expr`/`_Generic` over two
  braced lists (C); `'\xff'` and `4294967295u` under each carry, kept and changed values; enumerators truncated or wrapped in
  place (Microsoft mode); the trapped parenthesis of sizeof/alignof/typeof (A2's kw-snap-2 fix: these 5 + 3 assertions fail
  on m84off's older source). `arr[COND].s` and `__func__` after a string literal were already there.
- One case changed: zero-operand f9 is `__builtin_fabsf(float{})` (was `__builtin_abs(short{})`), so that the new `int` case
  has its own selector.

## Which edit each case catches: S/tables/m9-bites.md
m84off = forget_constant_origin compiled out. Kept there: E16 (`__extension__`, `__real` of `char{}`), E13 (`?:`: f19, f28,
value-2 cases), E2 (functional and static_cast of `T{}`), E4 (unary plus of `T{}`). M9 alone clears, in plain text, `?:`
and `__real` of a literal or enumerator. The site of each is inferred from the form, not from one build per edit.

## Not shown to bite
- M4 and the IL-node clears (E1, E9, E11, E12, E17, E18, E19, E22, E23) are direct assignments, still on in m84off. A2's new
  `clear_origin_of_explained_constant` calls (declarator.c, interpret.c, overload.c, folding.c) rest on the file-wide
  "no constant has both an expression and a field" assertion only; I have no program in which they make a difference.
- Casts and comma of a literal, builtins, reads, lists: cleared on m84off too; whether by M9 or by another clear takes a
  build with M9 off as well (not asked for).

## Waiting for
The recordings (item 5: every `.rto` line against the source), and the event's line format (item 6). State:
S/test-mutator-A2-state.md; generator S/test-mutator-A2/gen_field.py. No counsel call. Nothing of mine is running.
