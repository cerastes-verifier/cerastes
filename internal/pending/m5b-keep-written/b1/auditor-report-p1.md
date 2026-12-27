# Audit P1, session b1: Commit 1 (pin 9a224d16f2 to 27b2162025, guards, `pp_events.cpp`, record texts)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/b1, SP = /tmp/claude-1000/s/676674575445/scratchpad/p1 (my scratch: headers `fix/`, programs `t/` and `plus/`, `patch.py`, `run.sh`). I wrote nothing under W.

## Verdict

**Nothing in the code blocks Commit 1. The condition closes B1.**
- Every operator I placed outside every macro in a system header is refused, with equal places.
- None of the 3,609 operators of the 72 standard headers has equal places, so nothing there is over-refused.
- One record sentence is false and must be corrected before it is committed (S1).
- One older unsound shape stays open. It is stated in record 0017, but the new texts read as if it were closed (S2).
- The diff adds no inhale, assume or axiom, and no encoding rule.

**How I ran it.** I used scratch copies of `frozen/c1/cerastes` and `frozen/base/cerastes` in which only the compiled-in fixture directory string was changed to SP/fix. That let me use my own system headers without touching W. The checksums of `frozen/c1` match its SHA256SUMS. W's `src` equals the snapshot, and both source files are older than the build. "Accepted" below means the no-prover hook reached Silicon (exit 3). I used one Silicon run of the two allowed.

## Blocking

None.

## Should fix

**S1. `internal/decisions/0022-no-wrapping.md`, the 2026-12-27 bullet: "a unary `+` on the enumerator **or value** takes the mark off in C as it always did in C++" is false for a value.** With `enum fruit p`, all of these are refused at both pins [run]:

| Expression | C at c1 | C++ at c1 |
|---|---|---|
| `c == +p` | "values of two different enumerations" | "a signed integer that may be negative" |
| `RED \| +p`, `RED + +p`, `x ? RED : +p` | the "two different enumerations" refusals of 0023 and 0025 | "an implicit conversion of an enumeration value" |

- This fails closed. Delete "or value". Question 2022 speaks of enumerators only.
- The rest of the bullet holds [run]:
  - `c == +PEAR`, `RED | +PEAR`, `RED + +PEAR` and `x ? RED : +PEAR` go from refused to accepted in C, were accepted in C++ already, and gcc 16 and clang 21 give no warning.
  - `c == +NA` and `c > +NA` stay refused in both modes, for the reasons given.
- "gcc and clang warn, `-Wsign-compare`" is true in C only. In C++ g++ is silent and clang gives `-Wtautological-constant-out-of-range-compare`.

**S2. The whole pragma inside a system macro is still accepted, and a wrong program verifies.** This is `src/backend/pp_events.cpp`, the comment above `accepted_pp_event`, and record 0084 C5.
- Header: `#define DO(x) _Pragma(#x)` and, as its last line, `DO(GCC ivdep)`. The program is B1's loop.
- c1 with Silicon: **verified** with `r == 63`. `gcc-16 -O3` returns **2**, `-O0` returns 63 [run].
- Also accepted: `PR("GCC ivdep")`, `PR(S(GCC ivdep))`, `ID(_Pragma(S(...)))` and `CAT(_Pra,gma)(...)`. The old pin accepts all five shapes too, so this is not a regression.
- It is the hole stated in record 0017 item 4 ("or the operator"), with a rule owed in `notes/m8.md`.
- The new comment gives "a header's whole pragma binds to the program's loop" as a reason for the refusal, then says the driver's check closes the macro forms. That check closes only the split forms. C5's parenthesis reads the same way.
- Add one sentence to both: a whole operator inside a system macro as a header's last text stays accepted (0017 item 4). In 0017 item 4, "or the operator" now means only an operator inside a macro.
- The draft must-verify `system_pragma_operator_loop.c` pins acceptance of this position, with a harmless pragma. A later rule that refuses by position would have to change it.

**S3. A new refusal is recorded nowhere.** A system macro whose operand expands a predefined macro while the operand is scanned goes from accepted to refused.
- Examples: `#define FL _Pragma(S2(message __LINE__))`, and the same with `__GNUC__` [run, base against c1].
- Cause: version 2 puts the predefined macro in the chain. Its definition position is null, so `platform_position` says no.
- It fails closed and follows from C5 as filed ("every macro in it is a system file's").
- My search of the libstdc++, glibc and LLVM 21 headers on this machine found none with this shape.
- Add a sentence to the new `il-inventory.md` section, and preferably a test.

**S4. The snapshot holds no tests.** The must-fail tests for B1 are drafts in `S/drafts/commit1/`: `system_pragma_outside_macro_{stringized,paren,empty}` and the four `open_macro` ones.
- I read them, and their shapes are the right ones. B2's log shows 36 passes on them; I did not rerun it.
- They have to land in this commit, with a must-verify and a must-fail for 2022. I saw no 2022 draft under `drafts/commit1/`.

## The five questions

**1. Does the condition close B1? Yes.**
- *Refused at c1, places equal [run]:*
  - B1's three shapes and the split ones: whole, `_Pragma LP`, `_Pragma NONE`, `S(` open, `S(GCC` open;
  - macros beside or in the operand: an empty object or function macro before the operator (also over two lines), `NONE` between all operand tokens, and a program macro as the string, as `)` or as `NONE`;
  - layout: line splices inside the word and between all tokens, comments, tabs, UTF-8, a BOM, column 1 of line 1, a 70,000-character comment before it, two operators on one line;
  - inclusion: `#line` and a linemarker, a twice included header, a nested include, a header included by a macro name (from a system header and from the program), and an absolute path;
  - a function-like macro name of the program or of a system header left open just before the `#include`.
- *Header included inside a system macro's argument list:* places differ, and it is refused because the invocation is the program's.
- *`__pragma`:* an ordinary identifier here, so a front-end error. No event arises.
- *Trigraph splice:* a front-end error.
- *Precompiled headers:* `--pch` is not an accepted option.
- *Operand from the program behind a system macro:* 11 shapes, such as `PR`, `PR NONE`, `PR (`, `FN(_Pragma` and `DO(`. The back end's gate accepts them and the driver's split check refuses them, the same at both pins.
- *Equal places inside a macro:* none found. By `conv_line_loc_to_source_pos` they could only coincide if the 16-bit column wrapped, which over-refuses.
- *Differing places outside a macro:* none found. That routine copies the position for all text of the source line. The other branch, tokens inserted from a string, does not expand macros in the caller I read; I did not trace the other.

**2. `__COUNTER__` and attribute events: judged as at the pin.** For 7 of 8 probes the event listings are byte-identical. In the eighth (`z_c4`) both events have the same verdict and message; only the operator's chain differs. The code asks a counter event only for an empty chain, as before.

**3. Can a refusal be silent? No.**
- `holding_invocations` feeds only the message and the candidate places, never the verdict.
- For an operator outside every macro, the dropped candidates are operand macros.
- Without a place in a verified file, the report goes to the `#include` line. This was checked for a direct include and for one through the program's own header, with equal messages and lines at both pins.
- Without such a line, it is printed without a position and still counted (exit 2). The `refuse_pp_events` hook shows this.
- *Note, older:* for `PR ( S(` completed by the program, the driver's check reports line 1 of the system header, not a line of the program (invariant 7). It is the same at the old pin.

**4. Guards.**
- By the headers' defines, 9a224d16f2 has events version 1 and no `EDG_CONSTANT_ORIGIN`, so both files stop. I did not rerun the compile; B2 did.
- Every fork state before 8f77e97627 is refused.
- **Not refused:** 8f77e97627 up to 59dcfb6e98. 8f77e97627 itself lacks 0036 to 0039, 0044 and 0045, so holes 2013 and 2014 would be open behind green guards.
- This is reachable only with `CERASTES_EDG_SRC` or a hand-moved submodule. The `pop_macro` tests should catch 2014.
- "Field exists but is never set": no commit of this fork is like that, and I found no configuration macro that switches off the field itself. The guard could not detect it. Nothing reads the field in Commit 1, so it matters from Commit 2 on, where a must-verify test that needs `cno_literal` would show it.

**5. Record texts.**
- *0084 C5:* the clause and Audit C's parenthesis are true, apart from S2. The operand positions C5 asks for are not read yet. That is Commit 3 by the record's own plan.
- *0084 C4:* the exception for a call is a decision (question 2019) and is not built in this commit. The header paragraph says C4 is Commit 3's, so it does not mislead.
- *0022:* S1.
- *`il-inventory.md`, reproduced:*
  - 3,609 operators in 72 headers, all accepted at both pins, none with equal places, three chains longer;
  - 29 bare operators, all equal;
  - the line numbers in `il_def.h` and `macro.h`;
  - no reader of `origin` in cerastes;
  - a C `_Generic` that picks an enumerator, accepted before and refused now;
  - 4,036 runs for causes A to C, 14 for D, 10 for 0036, and 33 of the 62, against the tables it cites.

## Notes

- N1. The inventory cites `internal/pending/m5b-keep-written/b1/`, which does not exist yet. File Step 0 and B2's probes there with the commit.
- N2. Record 0074 item 18 still says "an empty chain is refused" as the rule. A pointer to C5's wording would help. The comment in `sysfix_pragma_operand.h` ("the front end expands them after it has recorded the operator's event") is out of date with version 2.

## Not determined

- The regeneration and refusal proof on `frozen/c1`: it was still running, and I did not repeat it.
- `sizeof(a_constant)` and the offsets (inventory, "L"), the 24,322-run tables themselves, and anything on macOS: not rerun.
- The fork's own suites at 27b2162025: not looked at.

