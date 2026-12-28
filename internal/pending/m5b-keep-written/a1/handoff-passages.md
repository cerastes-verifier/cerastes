# Passages of M5b keep-written, half A (2026-12-27), for the joined handoff

`internal/handoff.md` is not edited on this branch: half B merges `main` first and puts these passages into `main`'s text. They
replace the planning's (`../planning/handoff-passages.md`) where both speak of the same thing. Each block names its section.

## For the head
Half A of "keep what was written" is done: the EDG fork now marks every constant that was written as a literal and keeps the
expressions that one upstream commit dropped. **Nothing changes for a user yet:** cerastes reads the marks from half B on.

## §1 State
- **The fork.** Branch `cerastes-keep-written`, tip `27b2162025` (`59dcfb6e98`, which the suites and audits read, and one commit of text and comments), in the worktree
  `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork` (keep both: half B's pin commit moves the fork's
  `cerastes` to it). It is `cerastes` (`9a224d16f2`, the pin) plus nine changes: the kept expressions (0035), the mark on constants,
  the pragma operator's event with its operand, `__builtin_memcmp` as -1, 0, 1 (0036), three crash fixes (0037 to 0039), `_Generic` over an
  enumerator (0044), `pop_macro` giving back the macro that was pushed (0045). Nothing is pushed. Upstream `main` was still `6c9d69db9f` at the session's start.
- **cerastes.** Record 0084 and documents on the branch `m5b-keep-written`; no file under `src/`, `tests/` or `scripts/`.

## §2 Owner steps
1. **Push the seven bug branches and file the issues, when you like** (half B waits for neither). None of the seven is an upstream issue
   yet; the texts are `internal/edg_bugs/0035-*.md` to `0039-*.md`, `0044-*.md`, `0045-*.md`:
   `git -C /home/matt/Documents/cerastes/edg-compiler push cerastes-verifier 0035 0036 0037 0038 0039 0044 0045`.
   0035's commit message has one wrong sentence, about its second test; the bug file says which ("A sentence to correct").
   Four more upstream bugs are described and **not fixed** (0040 to 0043: two internal errors, an abort of the C++ generator, a sign of
   wide comparisons); no program verifies through any of them.
2. **Do not push the fork's `cerastes` yet:** it moves with half B's pin commit, which will ask you.
3. **Read, when you like, the draft for upstream** `internal/upstream/constant-origin.md` (the mark, the event); you file it.
4. **Start half B** when you have accepted the joint full check (question 1531 in `main`'s handoff; the pin move's close is in `main`
   already and half A is closed): `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written && claude --agent
   orchestrator --model opus --effort xhigh`, first message `M5b keep-written, half B, from Step 0 (.claude/plans/m5b-keep-written.md)`.
5. **Answer or review:** questions 2013 and 2014 (below, §8), and 2012 (settled by the session, fails closed), in `internal/questions.md`, "M5b keep-written,
   half A, session 1".

## §3 First steps of half B (beside the plan's §4)
Read record 0084 whole, with its "As built"; then `internal/pending/m5b-keep-written/a1/` as each step needs it. What half A found for it:
- **The guard** asks for `EDG_CONSTANT_ORIGIN` and for `EDG_PREPROCESSING_EVENTS >= 2`.
- **`expect:` lines, one question after Step 0** (measured at the fork's tip with today's encoder, no prover; all under
  `tests/scalar/negative/`; `il-analyst-5-report-1.md` has the table; the plan expected no change of category or line):
  `reject_constant_dropped_bound_wrong.cpp` loses its six lines: the front end reports `subscript out of range` at L36, since `compare` is 1 now;
  `reject_constant_dropped_sizeof_wrong` (one more category at L12), `..._converted_wrong` (L156 another category, L239 not reported),
  `..._loop_wrong` (one more, L12), `reject_mode_query_dropped_bound_wrong` (L13 and L14 become L15), `reject_mode_query_names` (L54, L55, L69, L73 missing,
  L56 new), `reject_statement_expression_dropped` (L19 becomes L20); `attr_dropped_using_enum_linkage.cpp` gains two warnings (L20, L22) by 0039.
  Every program stays refused. Half B's own rules will move some of them again: ask once, after they are built.
- **All 62 wrong programs are refused at the tip by today's encoder already** (58 with exit status 2, four with 3): what C1 adds is that the refusal
  no longer hangs on the front end keeping an expression.
- **The encoder:** `int b[x]` and `case x` with `x` the result of a `compare` end with exit status 3 today (rows 27, 29, 47, 48 of
  `wrong-programs.md`; fails closed); `unfold_aggregate` has to open an `enk_temp_init` node (six verified files); C1 (a) judges the
  scope reference's expression where a constant has both; a constant can hold an expression and a reference.
- **C1 (e), the one place where a mark can mislead:** in `__builtin_choose_expr(c, (struct P){8, 9}, (struct P){10, 11})` the members of the
  picked list hold "a literal", and so do the lists inside it. A reader that takes a member from the folded list judges every container
  around it, out to the constant that it started from (field or expression); the must-fail tests, a nested one too, are in the record's list.
- **The order in the reader:** `is_enumerator(c)` is asked before a constant's expression is read (`encode.cpp` about 18349 and 51333): C1 (a)
  comes first, or `_Generic` rests on the fork's 0044 alone.
- **The contracts of the 33 new must-fail tests:** at the fork's tip the front end computes the compilers' value in 30 of them
  (all but rows 35, 36 and 50, `noexcept`), so a contract with the old value fails by itself and hides a missing refusal. Write the contract with the *new* value: only the refusal
  (`unsupported_expression`) then makes the test pass.
- **Marks on aggregates that no list was written for** (Audit M, N4, N5; the fork's `ext_intf.rst`, "Constant Origins"): a member of class
  type that a list leaves out, and an aggregate that a class cast hands on. Safe while each member meets C1; Audit E looks at it.
- **Audit E (Fable) also reads record 0084's text after `365e4e492e`** (named in its "Consequences"): no Fable call has read it.
- **C5:** a chain can hold `__COUNTER__` "defined at no position": refuse it. "written at" can be wrong after an `#undef F` and a pop inside `F`'s own
  arguments (re-read M3, N1): the chain's test refuses that program and has to stay. The three operand positions each need a must-fail test.
- **Must-fail tests beyond the 62:** the programs of 2011 (`tables/to/p1.cpp`, `t2.cpp`), 2013 (`tables/f3/`) and 2014 (`tables/m3/pop.c`, with
  `pop1.c`, `r == 1`, as its must-verify twin, in both languages); `explicit(sizeof(int) == 4)`;
  the bytes of a function's name (`tables/to/`, `p6`, `p7`, `p8`, `p10`); a redefined libc++ macro between push and pop
  (`probes-audit-p/`); the keyword `__generic`; a type named twice with different spellings of one template argument.
- **The messages** "computed without keeping" print only when nothing else was refused; look at the texts in Step 0.

## §5 Known gaps
- **Until half B lands, in `main`, unsound (question 2011, your "A"):** `sizeof(__typeof__(__PRETTY_FUNCTION__))` and
  `char b[sizeof(__FILE__)]` verify with the front end's length; g++ prints another name (22 for 18), and another spelling of the path
  another size.
- **Until half B lands, in `main`, unsound (question 2013):** a `_Generic` that selects an *enumerator* is
  read as that enumerator, in expressions, array bounds and bit-field widths, in C and C++. The answer is wrong where a compiler sees
  another type than the front end does: confirmed by a run for a bit-field operand (`_Generic(p->ihl, unsigned int: B, default: A)`; gcc 16 takes
  `default`). A `_Generic` that selects anything else is refused.
- **Until half B's pin, in `main`, unsound (question 2014):** a macro that is redefined without `#undef` between `push_macro` and `pop_macro`
  and then undefined comes back with the second definition: a contract over it verifies with 2 where every compiler's program has 1.
  In the program shown cerastes warns about the redefinition.
- 1616 as `main`'s handoff has it, until the same commit.

## §8 Questions for the owner
**2013. Should a small session refuse `_Generic` in `main` now, before half B?** **Unsound**, in `main` since before this row, found by the
session's Fable audit and confirmed by a run. With `enum E { A = 1, B = 2 };`, a function that returns
`_Generic(((struct iphdr *)0)->ihl, unsigned int: B, default: A)` verifies with `r == 2`; gcc 16's binary returns 1 (a bit-field operand
has a type of its own there), clang 21's 2. The front end handed out the enumerator itself, and cerastes saw `return B`. The same happens to every `_Generic`
that selects an enumerator, whatever its operand; the result is wrong only where a compiler gives the operand another type than the front
end does. No verified test or example uses `_Generic`. The fork's fix (0044) is built and audited; it reaches cerastes with half B's pin. (a) **Wait for half B
(recommended; taken after 15 minutes without an answer):** the hole stays in `main` until then, stated above. (b) A small
session on `main` refuses the word `_Generic` in verified code now: a small change and a full check of its own (about
two and a half hours on clang4 when it is quiet), in a function that half B rewrites. **Default if you do not answer: (a).**

**2014. The same question for `#pragma pop_macro`.** **Unsound**, in `main` since before this row, confirmed by runs in C and C++:
`#define N 1`, `#pragma push_macro("N")`, `#define N 2`, `#undef N`, `#pragma pop_macro("N")`, and `int f(void)` that returns `N` verifies with
`r == 2`; the binaries of gcc 16 and clang 21 return 1. gcc and cerastes warn at the second `#define`; clang does not after a push, so clang
users may write it this way. With the `#undef` before
the second `#define` (the usual order) the front end is right. The fork's fix (0045) is built and audited. (a) **Wait for half B
(recommended):** its pin brings the fix, with both tests. (b) The small session on `main` of 2013 (b) refuses this too: a program that
redefines a macro without `#undef` while a push of it is open. One full check for both. **Default if you do not answer: (a).**

## Machines
*The old computer:* nothing of this row is left (the lane `~/cerastes-lanes/keep-written` and EDG's docker image are removed; `base` is
older and was not touched). *clang4:* nothing was started there. *This workstation:* the fork's worktree
`.claude/worktrees/keep-written-fork` with its branch stays for half B; the clone's branches `0035` to `0039`, `0044` and `0045` stay for you.
Half B builds everything anew: no build is left.
