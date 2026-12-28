# test-mutator-A2, report 2: the event's tests (item 6)

## Outcome
[run] Written, under S/test-mutator-A2/ev/out/ (not in F: waiting for edg-backend-A3 to say F is its own).  On **m-ev**
(its WIP df0931aea9, stock) the listings equal my predictions line for line: C++ 27/27 events (GNU, clang), C 27/27 (GNU
c17, clang c23), Microsoft 10/10; each //match_regex matches, and fails on a changed line.  Against the pin's listing the
chains differ in 14 events and no line has positions, so they bite the change.

| file | what |
|---|---|
| GH-pp-events-operand.sft.cpp, -c.sft.c, pp-operand-sys.h | direct; program macro; macro argument; stringized; pasted; nested; system macro (operand, whole operator); program literal / program macro / stringized program text / literal inside a system stringize / `L ## x` into system macros; "(" ")" from other macros; four lines; operator from a macro; three in one invocation; twice-expanded argument; command line "("; an operand raising __COUNTER__; a skipped group (no event) |
| GH-pp-events-operand-ms.sft.cpp, pp-operand-ms-sys.h | __pragma: direct, macros, lines, recognized (pack) and unrecognized pragmas, system macro with the program's argument |
| the same three with `-written` in the name | require FULLY_RESOLVED_MACRO_POSITIONS 1, predict every "written at"; **never run** |

Generator: ev/gen_event.py (edit this, not the files); ev/compare.py <label> <files> diffs a build's listing line by line.
A chain at its limit and the shared-chain cases are the existing GH-pp-events-chain{,-limit,-shared}* tests (their
recordings change with the format: I review them with the new ones).  Two predictions were wrong and are now as observed,
with a reason: a later operator of one invocation holds only its own operand's macros (as the pin's chains do); a
__pragma of an unrecognized pragma expands nothing, so its chain is empty.

## For you
1. **The stock suite configurations have FULLY_RESOLVED_MACRO_POSITIONS off** [run], so "written at" is never printed there:
   the new positions are only visible on a build with it on, and the `-written` tests would be skipped by edg_x86_64.
   Needs from edg-backend-A3 a lane label built with -DFULLY_RESOLVED_MACRO_POSITIONS=1 to run and record them (or say
   drop them; then nothing in the fork shows where an operand's token was written).
2. **Record 0084 C5, rule text, for half B (not a fork fault).** C5 asks for system macros and three system operand
   positions.  [run, pin cerastes-fe, IL positions] a stringized token's own place is its first constituent's: with a
   system `SYS_STR(pre w post)` and the program's `w`, the literal's own start and end both lie in the system header.
   [inferred] so `SYS_X(<program text>)` written in the program can give an all-system chain and operand (cases SYS_MID,
   SYS_PASTE, SYS_OFF(4997)); only the operator's position and the invocations' positions show the program.  Today's
   accepted_pp_event asks both (seq and orig_seq) and refuses them: C5 must **keep** those two tests, and its sentence
   names neither.  Read literally, without them, it would be unsound.
3. Observed, fail closed: the pragma's chain now holds `__COUNTER__ (...; defined at no position)`, and the __COUNTER__
   event's chain holds `_Pragma (...; defined at no position)`.  cerastes refuses a predefined macro in a chain, so a system
   header's operator whose operand uses a predefined macro would now be refused where the chain was all system before
   (for half B's Step 0 comparison; I know of no header that does).
4. __pragma takes neither "(" nor ")" from a macro (front-end error on the pin), so there is no such case.

No counsel call.  Nothing of mine is running.
