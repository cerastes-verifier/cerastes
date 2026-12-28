# M5b, "keep what was written": the front end explains every constant, and cerastes accepts one only by a positive sign (two halves; 2 sessions, likely 4): plan

Planned 2026-12-26 on the branch `m5b-keep-written` (cut at the pin move's Commit 2, `5408be799f`; Commit 3,
`9ee8ac2ba2`, is taken over by §8's first step). Repository copy: `.claude/plans/m5b-keep-written.md`. Surveys by
reading, IL probes with the pin's front end, a prototype of the fork fix and a cold read were made at planning (the
owner, 2001); nothing under `src/`, `tests/`, `scripts/` or in the fork was changed.

## Context

**Why.** The pin move's Commit 3 closed five wrong verifications with rules that each test what is *missing* (a
position, a call mark, a name in the text). One class stayed open (1616): the front end folds a constant, drops the
written expression, and the constant then looks in the IL exactly like a written literal. The owner ordered the fix in
the fork, prepared for upstream, "and then allow this again" (1610), as the next session (1616).

**What a user gets.**
- **The last wrong verifications of this class closed:** the 33 programs of 1616's kind that verify today (`constexpr int
  x = (int)sizeof(char[DIFF]) + 0 * (int)sizeof(std::string_view("").find('a'));`: front end 2, compilers 1) are refused,
  by a rule that cannot be passed by leaving something out.
- **The everyday form that loses its expression today keeps it** (below), so the strict rule does not refuse it.
- **Back:** `sizeof` of a call or of a temporary in a C++ array size. `std::string_view("c").compare("a")` is 1 in the
  front end too. Four front-end crashes become ordinary errors.
- **Stays refused, each with a home** (§1, D5): lambdas, run-time bounds in C++, calls in an array size, queries of the
  evaluation mode, the size of a library class.

**The owner's answers at this planning** (2026-12-26):
- **2000** The record is **0084** (0082 is M4.5e3's by its approved plan, `2322d59e21`; 0083 cxx-library's).
- **2001** "Probes and a fork prototype": run; results below.
- **2002** In: `sizeof` of a call in a bound; the `using enum` crash. Not in: taking the text gates of 1610 and 1611 out
  (a second net until `constexpr` functions come, M6/M7); template arguments that keep their expression (M5's planning).

**Settled by the planner, for his review** (each fails closed or has no soundness content):
- **2003** Both a mark and the kept expression, with separate roles (D1). **2004** The mark's rules M1 to M9 (§2).
- **2005** Record 0084 is filed before the fork's code (invariant 6), as a documents commit on this branch.
- **2006** Five bug files, 0035 to 0039, each a branch from upstream `main` `6c9d69db9f` (upstream's tip today); the mark
  and the pragma operator's event are commits of the series. Upstream is not merged again (1048 stands).
- **2007** The fork's `cerastes` moves (a fast-forward) only with half B's pin commit: half A changes nothing a live session reads.
- **2008** Fable (1401): half A: the advisor reads §2 with A0's tables, and Audit M (the mark). Half B: Audit E (the
  acceptance rule and the last gate). Everything else Opus.
- **2009** A refusal that table T-W shows missing is built in half B without a further question when it only refuses
  (`noexcept` of a library call is known: C6); a rule that would accept more is a question.
- **2010** The driver's check of the annotated reading for pragma operators stays (the owed note said it "could go"):
  an equal rejection corpus would not show that the event covers it. Home of its removal: M8.

**What the planning found** (reports, probes, tools: `internal/pending/m5b-keep-written/planning/`; [run] marks a run).
- **One upstream commit drops all four probes:** `20f4cc541d` (2026-09-02, "aborts uncovered by overnight testing", no
  test). `evaluate_expr` (`interpret.c` 36854 to 36868) records no expression when the tree "mixes" file-scope and
  function-scope nodes; its result is always a `local_constant()` in file-scope memory, so the test is always armed. The
  mixed test follows a constant into its own expression, and `find`'s default argument `size_type __pos = 0` is a
  file-scope constant with a cast behind it.
- **An everyday form is hit [run]:** `enum { W = 2 * 8 };` at namespace scope and `constexpr int x = W + 1;` in a
  function: the 17 has no expression and a position. `V = 5` in its place, a `const int`, a bound, a `case` label and
  every C form tried keep theirs: no dropped constant was found in C.
- **The prototype [run, old computer, cerastes's configuration]:** in `check_node_for_mixed_memory_regions` (`il.c`
  27171) the walk does not go below an `enk_constant` whose constant lies in file scope (9 lines). All four probes and
  the enumerator form then keep what was written (a bound as a reference on the function's scope, a `case` label and
  an initializer on the constant); `x9_find`'s statement expression needs no copy; nothing aborts. **Over 5,301 test
  and example files of Commit 2's tree** (all 1,364 C++ ones; 3,937 C: `scalar`, `annotations`, `vlibc`, `il`, the
  examples, every tenth of `memory`) the IL of both front ends was compared: **no file gains or loses an expression or
  a scope reference** (319 differ by the time of compilation alone). The walker's listing is blind to the change. Not
  run: the fork's suites (IL write and read, lowering, the generating back ends).
- **A literal has `expr == NULL` by design** (`il_def.h` 4798). Other drop sites exist, and some can keep nothing in
  principle: a template argument at its instance (`BACKING_EXPR_FOR_NONTYPE_TEMPL_ARG` is FALSE for cerastes), an
  enumerator without `=`, subobjects that the interpreter makes, long static initializers, `#if`.
- **A mark costs no layout:** `a_constant`'s bit-field run holds 34 bits on Linux (31 on macOS); two more change no
  size or offset. It is known to `il_def.h`, `il_alloc.c`, `il_display.c` and the sharing key (`il.c` 9019); not to
  `il_write`, `il_read`, `il_walk`, `trans_copy`, `pch`.
- **EDG's own flag of this kind is inherited wrongly:** `is_simple_zero` survives `(int)0`, `+0`, `(1, 0)`, `c ? 0 : 1`,
  whose results start as a copy of an operand. No one function sees every fold; about 70 sites attach an expression to
  a constant; operands are copied at about 150. So the mark gets rules of its own and a second net (M9).
- **In the IL [run]:** `(5)` is one constant with the parentheses' range and no expression; `long l = 3;` is a cast
  over the literal; `+6`, `(int)8`, `-1` keep an expression; `int z {};` is a zero with no position, expression or
  flag; `P p = {7};` has no constant for the member left out. `end_position` is on every initializer: no sign.
- **cerastes's readers** (Commit 3): `constant_as_written`'s last line accepts "has a position"; four readers never
  ask, five ask in silence; C bounds are not judged; `FrontEndsOwn` covers a whole element expression.
- **Inventory:** 62 programs verified or accepted wrongly in the five reports; 17 have a test of their own, 12 more a
  sibling, 33 (1616's kind) none. All files are copied. Two cold reads: `planning/cold-read-*.md`.

## 0. Start

- **Half A, the owner's command** (any time; it may run beside live sessions): `cd
  /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written && claude --agent orchestrator --model opus
  --effort xhigh`, first message `M5b keep-written, half A, from A0 (.claude/plans/m5b-keep-written.md)`.
  **Half B:** the same command, `half B, from Step 0`. **Start condition of half B:** `main` holds the pin move's close,
  the owner has accepted the joint full check, and half A is closed; else stop and tell him. Then `git -C W merge main`
  (never a rebase; `handoff.md`: `main`'s text with this row's passages put back; `status.md`: every entry; `plan.md`:
  each side's rows).
- **Worktree** `W` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written`, branch
  `m5b-keep-written`. It has no submodules and no build; half A needs none here. Half B: `git -C W submodule update
  --init --reference` against the main checkout's modules, then `scripts/bootstrap.sh`. Session directory `S =
  W/build/m5b-keep-written/<a|b><k>`; kept reports `internal/pending/m5b-keep-written/<a|b><k>/`. **Never `cd` into a
  worktree:** `git -C`, absolute paths.
- **The fork.** Clone `C` = `/home/matt/Documents/cerastes/edg-compiler`; its own checkout is the owner's: no command
  runs there but `git -C C worktree add` and `remove`, `bundle create` and `fetch .`. `F` =
  `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/keep-written-fork` (absolute): `git -C C worktree add -b
  cerastes-keep-written F 9a224d16f2`. Each bug: `git -C C worktree add -b 00NN F-00NN 6c9d69db9f`, one commit with its
  test, then `git -C F merge --no-ff 00NN`, its worktree removed, **the branch kept** (the owner files from it). First:
  `git ls-remote https://github.com/edgcpp/compiler refs/heads/main`; if it is no longer `6c9d69db9f` the handoff says so
  and the branches still start there. **In half A no file of `W` under `src/`, `tests/`, `scripts/`, `cmake/` or
  `third_party/` changes; nothing is pushed; nothing is filed upstream.**
- **Machines.** Fork builds and suites: the old computer (the owner: free for EDG builds), the lane
  `~/cerastes-lanes/keep-written`, its load looked at first; commits reach it as a `git bundle` of `C`'s branches or an
  export, never by a push. The handoff's §4 binds for everything else. **Tools** (copy and re-point, never run in
  place): the planning's `internal/pending/m5b-keep-written/planning/tools/` (`build.sh`: a stock `cpfe` and a
  `cerastes-fe` in cerastes's configuration from an exported tree, 90 seconds; `rrun.sh`; `cmp2.sh`; the awk
  summaries); the fork's suites: `internal/pending/m5b/s3/tools/` (`run.sh`, written for clang4's clone; `edgbuild.sh`,
  `cmp_run.py`, `sft2.py`). Half B's comparison and proofs: `internal/pending/s14/s1/tools/` (`baseline.sh`,
  `rejtexts.py`, `cmpreg.py`, `cmptexts.py`, `cmpvpr.py`, `sidecut.sh`, `land.sh`), `internal/pending/m5b/p1/tools/`
  (its README; `memrun`, the watchdog, `static-stages.sh`) and `internal/pending/m5b/s3/part-e/`.
- **Read at start** (about 127 KB: this plan 43, which is over its 40 with two halves and a record's rule text in it;
  the handoff as it stands 53; the amendment 11; record 0084 about 9; the README 11): this plan; `internal/handoff.md`; record 0020, "Amendment (2026-12-26 ...)"; record 0084 once filed;
  `internal/edg_bugs/README.md`. Half B also: half A's final report and tables T-I, T-O, T-V. To the briefings only: the
  planning's reports and `wrong-programs.md`; records 0005, 0009, 0066; 0024 items 2, 3, 6; 0017 item 5; 0074's
  amendment of 2026-12-26; 0011 item 4.

## 1. Decisions, with their evidence

**D1. Both, with separate roles (2003).** *The expression alone cannot be the sign:* a literal has none by design, so
whatever the fork keeps, a site that it misses still looks like a literal and is verified. *The mark alone would refuse
ordinary programs:* under a strict rule the enumerator form above is refused. So **the mark makes acceptance positive
(a miss is refused), the kept expression keeps programs accepted.** What the fork now keeps is thereby *seen*, not
refused: a wrong program whose expression is kept must be refused for what it holds (a call, a size or `noexcept` of
the library, a type picked by a template argument). Table T-W shows it for each of the 62.

| | Layout of the IL | The fork's readers | cerastes's readers | A miss |
|---|---|---|---|---|
| Expression at every site | none | 14 kinds of site, some impossible in principle; the generators' output and mangled names change | none new | verified |
| Mark (built) | 2 bits in a free run | 4 files | `constant_as_written`'s last line; every reader asks | refused |
| Expression at the one upstream regression (built) | none | 1 function | none new: a kept expression is judged as today | refused, by the mark |

**D2. What the fork keeps:** the expressions that `20f4cc541d` drops, by a narrower mixed test. Not built: a list of
written bounds on the scope (edg-backend-J's proposal: with the mark a bound without expression is refused, so nothing
needs it); the other drop sites (D5).

**D3. How cerastes notices a constant that the front end does not explain.** (i) Every reader of a constant's value
asks one function, which accepts only by a sign (C1); none asks in silence or not at all. (ii) A last gate applies C1
to every constant of a verified function and of the file's own entities, read or not, bounds and template arguments
included, in C and C++ (C3): `(void)sizeof(...)` leaves a constant that no reader reads. (iii) The fork defines a
feature macro, and cerastes does not compile without it. (iv) Must-fail tests keep the miss path alive on forms that
stay unexplained by design (a non-type template argument `2 + 1`; T-O's leftovers). (v) Table T-N lists every place
where the IL holds a number from a written constant expression without an `a_constant`.

**D4. The mark is not forged in silence** (the unsound direction): M3 to M5 with M9 behind them, a fork test for every
form of M5 in a context that records no expression (a template argument outside a template), T-C's list checked
against one made by the compiler, Audit M, and cerastes's own conditions (C1 b).

**D5. Form by form.**

| Refused since | After this row | Home of what stays |
|---|---|---|
| 1607 a run-time bound in C++ | stays | M8's inventory: not standard C++, no consumer |
| 1608 a lambda, read or not | stays | M7 (`internal/notes/m6-m7.md`, last section) |
| 1609 the closed list of a bound | stays, on every bound (none is hidden any more); **back:** in a `sizeof` operand inside a bound a call, a braced temporary, a member of one (2002) | a call in a bound: the compile-time model, M6/M7 |
| 1610, 1611 the text gates | stay as a second net (2002) | with `constexpr` functions, M6/M7 |
| 1614 a constant without what was written | the positive rule; the message stays for real misses | each miss: T-O's leftovers, M8 |
| 1616 (open) | **closed** | |
| 1615 the size of a library class; 1617 (open, stated) | as they are | the cxx-library session (record 0083) |
| `compare`'s value | agrees with the compilers; a call in a constant stays refused where it is today | the compile-time model |
| a template argument outside a template | refused unless one literal token | M5's planning (`internal/notes/m5.md`) |

## 2. Rule text (record 0084, "What the front end vouches for in a constant"; filed as Commit R)

**F. The fork.**
- **M1. The field.** `a_constant` gains a two-bit field (name: the implementer's with counsel), default 0, "not
  vouched for"; 1, "a literal": the value and type of one literal token (integer, character, floating, `true`, `false`,
  `nullptr`, `__null`), or of the string literal tokens that the language joins, with nothing applied but parentheses
  and an implicit conversion that records `orig_type`; 2, "a zero of the front end's own": the value of an
  initialization that writes no value (`{}`, a member or element that has no initializer of its own, the `return` added
  to `main`); 3, "an address as written": `&name` or the decay of a named array or function, offset zero.
- **M2. Birth.** Value 1 is set where the primary-expression scanner makes an operand from a literal token (`expr.c`
  45873, 45893, 45964, and the keywords' sites 45918, 45938), by the token's kind: not for a constant that a module or
  an injection supplies, not in the lexer (`#if`, pragmas, attributes). Values 2 and 3 only at T-O's sites.
- **M3. Default.** `clear_constant` sets 0: a result that the folder or the interpreter builds is not vouched for.
- **M4. Losing an expression never leaves a mark.** A constant may hold an expression and the field; readers take the
  expression. `copy_constant` from a constant with an expression or a scope reference sets 0, and so does every site
  at which a constant loses an expression that it had, or is copied without it, a raw copy that leaves a scope
  reference behind included (T-C, part 2: a closed list by search and by the compiler's list).
- **M5. A copy of an operand is not a literal.** 0 is set at every grammar form whose result can be an operand's own
  constant: unary plus, a cast (same type too), `?:`, the comma, GNU minimum and maximum, `_Generic`,
  `__builtin_choose_expr`, `__real` and `__imag`, a builtin that returns an argument (`__builtin_expect`, `abs`, `fabs`,
  `ceil` and their kin), the value of a named constant, of an enumerator and of a template parameter, an enumerator
  made by increment or truncated in place. A site that hands on an IL constant itself copies before it clears.
  Parentheses keep the field. T-C, part 1, is the closed list by grammar form and by site.
- **M6. Sharing.** The field is part of the strict comparison of shared constants.
- **M7. Shown.** `il_display` prints it when it is not 0. A feature macro (`EDG_CONSTANT_VOUCHERS` or the
  implementer's name) is defined beside the series' others; `ext_intf.rst` states M1 to M9.
- **M8. What it does not promise.** IL written and read back, and a template instance's copies, may lose it; they never gain it.
- **M9. The range guard** (a second net behind M5). Where an operand's constant becomes a constant of the IL, before
  any range is stamped on it (T-C, part 3; `overload.c` 27435 and `expr.c` 58324 among them), value 1 survives only if
  the operand's source range equals the constant's own in all four coordinates (`seq`, `column`, `orig_seq`,
  `orig_column`). The parenthesis scanner makes the same comparison first and only then hands its wider range to the
  constant; the joined string and the converted literal take the positions along. A form that M5 forgot widens the
  operand's range and loses the field here. **Built only if** T-C's part 3 finds at most 12 sites and T-V's second pass
  stays empty with it; else it is left out, record 0084 says so, and Audit M is told.
- **K. Kept expressions.** A tree that refers to a file-scope constant is not "mixed" for that reason: the expression
  behind such a constant is the constant's own. The walk stops only below a constant that lies in file scope and whose
  own expression is absent or lies in file scope too; the drop of `20f4cc541d` stays for trees mixed otherwise.
- **V.** `__builtin_memcmp` folds to -1, 0 or 1. **E.** A pragma operator's event carries the macros that its operand's
  tokens came through and the positions of `(`, the string and `)`.

**C. cerastes.**
- **C1. A constant is accepted only when** (a) an expression stands behind it, found as a node (its own, or the one
  that the scope's reference yields: the flag alone is no sign), which is then what is judged; or (b) the field says "a
  literal", it has no expression and no reference, and `orig_type` is NULL or names a conversion that cerastes's own
  conversion check accepts; or (c) the field says "a zero of the front end's own" and its value is zero; or (d) it
  defines an enumerator for which the IL records no initializer (a null `enum_value_range`), the enumerator before it
  in the same enumeration meets C1, and its value is that one's plus one (0 for the first), which cerastes computes; or
  (e) it is a container (an aggregate, a repeat, a designator) whose members each meet C1 (one that meets (a) as a
  whole, a temporary `S{1, 2}`, covers its members); or (f) the field says "an address as written" and its offset is
  zero; or (g) its kind has a row in T-O and it meets the condition that the row states. Everything else is refused
  where it is read, `unsupported_expression`, "a constant that the front end computed without keeping what was
  written". A position, a value of zero, a string's kind, a keyword flag and "inside an element" are signs no longer;
  a position outside the verified files excuses nothing that a verified function reads.
- **C2. Every reader asks C1,** the four that did not and the five that asked in silence included. Record 0020 item 5's
  exception stands here and in C3: a `static_assert` whose condition calls a library function is the front end's alone.
- **C3. The last gate.** Behind every other refusal, in C and C++: every constant that the IL of a verified function
  holds (its scopes' constants, its expression nodes, the scope's references), the `bound_constant` of every array type
  and the template arguments of every type that it names, and the constants of the file-scope entities at positions of
  a verified file meet C1. An array type with a count and no `bound_constant` is accepted only where T-N shows that the
  count is its initializer's. One report a line, none on a line that has one. What stands *behind* an accepted
  constant is judged by today's readers: the encoder where it encodes it, `reject_bounds` for every bound in C++.
- **C4. Bounds.** Record 0020's list stands. In a `sizeof` or `alignof` operand inside a bound, what is accepted is what
  the same operand is accepted as outside a bound; the refusals of a run-time bound, a lambda, a statement expression
  and a library class's size stand there too.
- **C5. Pragma operators.** An event is the platform's only when its chain is not empty, every macro in it is a system
  file's, and the three operand positions lie in system files. The driver's check stays (2010).
- **C6.** `noexcept(e)` is refused where `e` calls or names a function of the C++ library: its answer is the library's
  (1615's reason; `f05`). Any other refusal that T-W shows missing is built the same way (2009).
- **Why sound.** A wrong value reaches Viper only through a constant that C1 accepted. (a) is judged as written, by
  rules that T-W checks on every known wrong program. (b), (c) and (f) rest on M2 to M5, and on M9 where it is built:
  the field is set at a handful of places, lost wherever a new value is made, an expression is lost or a range grows,
  and a place that forgets to set it refuses. Trusted beyond that: the lexer's value for a token, as before.

## 3. Half A: the fork (1 session, likely 2)

**A0. Tables and reproductions** (no fork commit yet). *edg-backend-A* sets up `F`, the lane, stock builds of upstream
`6c9d69db9f` and of `9a224d16f2`, and `cerastes-fe` in cerastes's configuration (the planning's `build.sh`, from an
export of `CMakeLists.txt`, `cmake`, `src`, `include`, `scripts`). *il-analyst:*

| Table | Question | Expected; else |
|---|---|---|
| **T-U** (60 min) | each bug on unmodified upstream `main`: 0035 by something a stock tool shows (the C++-generating back end prints the number for the expression; `--il_display`), 0036 by `constexpr-string`'s values, 0037 to 0039 by the crash | all five reproduce; one that does not gets no bug file (README), is fixed on `cerastes-keep-written` if it reproduces there, and the owner is told |
| **T-V, first pass** (90 min; the pin's front end) | every constant without an expression that is reachable from the scopes of a verified or `error` test (not chosen by position: shared and front-end-made constants have none), grouped by kind, flags and making site | the groups are T-O's rows: nothing that a verified test holds is left without one |
| **T-O** (120 min) | a row for every group of T-V and every `ck_*` kind that the encoder reads: `{}`, `T()`, a member with and without an initializer of its own, `main`'s `return`, a temporary's elements, a designator and a repeat, `&name`, a decay, an address with an offset, `enum { A = 1, B }`, a string and a concatenation, `nullptr`, `__null`, `#embed`, a user-defined literal's operand, a class-valued default argument, a floating constant, a pointer to member, a dynamic initialization, a predefined macro's number (`__INT_MAX__`, `__LINE__`), a system macro's literal (`INT8_MAX`): which function makes the constant, which value of the field it gets there, and which clause of C1 it meets | every row meets a clause, or is listed as refused with its home; a new clause or a (g) row's condition is counsel's to read and goes into §2 before Commit R |
| **T-C** (180 min; with edg-backend-A) | part 1: M5's forms by grammar (C23 and C++20 with GNU extensions) and by site, **checked against the compiler's own list**: a throwaway build in which `a_constant`'s copy construction and assignment are deleted names every raw copy of a constant or an operand; each line is "moves the same written thing" or "makes another value". Part 2: the sites of M4. Part 3: the sites of M9, and for each form of part 1 whether the operand's range grows there | the survey's and the cold read's sites (`folding.c` 2299, 3643, 4266, 4835, 6638, 11878; `exprutil.c` 8726, 17342, 22671, 23142; `expr.c` 5580, 20343, 29991; `il.c` 21652, 21655, 22767, 23107; `decl_spec.c` 5643, 5666, 5706, 6102) and what else is found. If the throwaway build cannot be made to list them: a search by pattern, and Audit M is told. A form whose range does not grow rests on M5 alone and is marked for Audit M |
| **T-D** (30 min) | which recordings of the fork's suites change when `il_display` prints the field | fewer than 40: printed always; else under a debug flag, and M7 says so |
| **T-N** (60 min; for half B) | every place where the IL holds a number from a written constant expression without an `a_constant`: an array's count without `bound_constant`, a designator's index and a repeat's count (`il_def.h` 5347 to 5581), a bit-field's width, an alignment, a vector size, `explicit(bool)`, `noexcept(bool)`; and the cerastes rule for each | an array's count without `bound_constant` only from its initializer; every other one a construct refused today; one that is read and not refused is a blocking finding for half B, with the sign it would need |

**Commit R** (documents, on `W`; after A0's tables): record 0084 from §2 with T-O's and T-C's lists as its tables,
after **the advisor's read of §2 and the tables (Fable)**; amendments of 0020 (the last section's items 5 and 7 point to
0084) and 0024.

**Fork commits** (each with its test under `tests/tests/changes/GH-*.sft.{c,cpp}`, its recordings, a
`src/pending_changes/` entry, subject ending `[GH #?]`, no trailer; *edg-backend-A* holds `F` and the bug worktrees):
1. **0035** (from upstream): K. The prototype (`planning/proto-mixed.diff`) is evidence, not the commit: the condition
   is K's, read against all five callers of the mixed test (`interpret.c` 36857; `il.c` 5687; `exprutil.c` 10182;
   `expr.c` 54758 and 54768, which only the C++-generating build compiles) and against `do_fs_constant_fixup`'s
   assertion; its test's recorded output shows the expression (T-U's observable).
2. **The field** (series; `il_def.h`, `il_alloc.c`, `il_display.c`, `il.c`, `expr.c`, `exprutil.c`, `folding.c`,
   `decl_spec.c` and the files of T-C, `ext_intf.rst`): M1 to M9. Tests: one per row of T-C part 1 in a context that
   records no expression; one per row of T-O; `(5)`, `long x = 3;`, `"a" "b"`, `f<3>` to a `size_t` parameter (the carry
   in `cast_operand_full`, `exprutil.c` 10720, for an implicit conversion that records only `orig_type`); a shared zero.
3. **0036** (from upstream): V (`interpret.c` 13024: only the `void*` path of `memcmp` gives the host's byte
   difference; `strcmp` and its kin give -1, 0, 1); the imported clang test `constexpr-string.sft.cpp`, which records
   131, 128 and 255 today, then records 1 and -1.
4. **The event** (series; `macro.c` 6924, where it is recorded before `scan_pragma_operator` runs; `macro.h`,
   `ext_intf.rst`): E; the line of `--list_preprocessing_events` gains the operand, so the `GH-pp-events*` recordings
   change and are reviewed line by line.
5. **0037** (`_Noreturn void f(void), g(void);`, C11 and C23; `decl_spec.c` 10811), **0038** (`gnu::noreturn` on a
   parameter and in a type-id; `attribute.c` 8517; under ASan or valgrind to see what is read), **0039** (`using enum`
   with an attribute at class scope; `class_decl.c` 34383; the severity as gcc and clang have it), each from upstream:
   all three sites are upstream code by blame.

*test-mutator-A:* the fork tests of 2 and 4 from the tables (the implementer writes each bug's own test);
`internal/pending/m5b-keep-written/wrong-programs.md` (62 rows from the planning's inventory: report, program, file,
cause, the rule expected to refuse it). *il-analyst, after commit 2, with `cerastes-fe` built against `F`:*
- **T-I:** the IL of every test and example by the pin's front end and by `F`'s (`cmp2.sh`, with the field's line and
  the two lines of the compilation time taken out first): every file whose constants differ, with the cause. Expected:
  Commit 3's dropped-constant tests and no file of Commit 2's tree.
- **T-V, second pass, the dry run of C1:** a script applies C1's clauses to the IL display of every verified and
  `error` test (the constants reachable from its scopes, the bounds and template arguments of its types): every
  constant that meets no clause, by kind and making site. The script cannot know cerastes's conversion check or which
  functions are verified, so it reports those cases apart. **Expected: none. One that exists is closed in the fork in
  this half (a sign at its site, T-O's row) or goes to the owner; half A does not close with one open.**
- **T-W, first pass** (by reading, 120 min): for each of the 62, from its IL display at `F`'s tip, the constant or
  expression on its wrong value's path, and the rule expected to refuse it: an unexplained constant, a visible call, or
  the row's own rule (1615 for the four library-size rows; C6; record 0024 item 6 through C3's template arguments for
  `u01`). **A wrong program with no such rule is told to the owner at once;** the binary's answer is Step 0's.

**Suites** (the old computer; M5b's six suites in two configurations, 45 minutes a run; clang4 if the handoff's §4
offers it): all six on `9a224d16f2` once as the base, on `cerastes-keep-written` after commit 2 and at the final tip;
on each bug branch its own test and the suite that holds its recordings, against the same suite on `6c9d69db9f`. No
result differs from its base but the recordings named above.
**Audit M (Fable, `xhigh`, 120 min; the session's one):** M1 to M9 against the fork's diff: a path on which a constant
that stands for more than one token keeps value 1 or gains value 2 (T-C's rows that rest on M5 alone first; raw copies
that pass `copy_constant` by; an expression lost at a site that part 2 lacks; the sharing table; the carries of
parentheses and of the implicit conversion). **Audit X (Opus, 75 min):** commit 1: the five callers; whether a
file-scope constant can point at a function-scope expression (`exprutil.c` 23139); what the stopped walk also skips
(`ck_dynamic_init` in aggregates, template-parameter constants, scope references); a tree now recorded that dangles
after a move or is lost on IL write and read; then commits 3 and 5. **Audit P (Opus, 45 min):** commit 4 against record 0074.
**The close of half A:** `internal/edg_bugs/0035-*.md` to `0039-*.md` in the README's format and its index;
`internal/upstream/` gets the series' two additions; `internal/notes/m5b.md`: **at every later merge of upstream into
the fork, T-C's compiler-made list is made again and its difference read** (new code that copies a constant); the
status entry; `handoff-passages.md` (the owner may push `0035` to `0039` and file the five now; `cerastes` is pushed
after half B's pin commit); the lane and the bug worktrees removed, `F` kept for half B. Split points: after A0, after
each fork commit.

## 4. Half B: cerastes (1 session, likely 2)

**Step 0: the comparison** (no repository file changes; the pin move's Step 0 with its tools). *edg-backend-B:* the
baseline of `W` at the pin; a second build on `F`'s tip (`CERASTES_EDG_SRC=<F> scripts/bootstrap.sh --build-only`); then
every `.vpr` and map, the rejection corpus with raw texts, the walker listing and oracle, the two readings, the
`golden` and `frontend-*` files, the probes, and the 62 programs through both binaries (T-W's second pass: which of
them today's rules refuse once the expression is kept). *il-analyst:* each difference's cause from T-I. *The
orchestrator:* `S/comparison.md`; **Audit C (Opus, 60 min):** no must-fail test verifies at the tip, no rejection
vanishes without a named fork commit. **Then the function table:** for every live branch (`git branch --no-merged main`), `git diff
main...<branch> --stat -- src` and the `@@` lines of each file below; a function that a live session has edited is not
edited here without counsel's word on the merge. This row's functions: `encode.cpp`: `constant_as_written`,
`kept_constant`, `note_constant_not_kept`, `FrontEndsOwn`, `AtCaseLabel`, `init_element_value`, `is_zero_constant`,
`seq_opcode`, `lone_zero_chain`, `fn_source`, `heap_is_null`, `constant_int128`, `address_constant`,
`check_array_bound_constant`, `check_one_type_bound`, `bound_constant`, `bound_form`, `reject_bounds`,
`enumerator_literal`, the enumeration check, the `noexcept` reader, `Encoder::run` (two lines);
`annotation_checks.cpp`: `small_constant_value`; `register_attributes.cpp` (the guard); `pp_events.cpp`:
`accepted_pp_event`. **Flips:** none is known, so none is approved with this plan; every changed `expect:` line is one
question after Step 0, and only those tests wait. Commit 3's `reject_constant_dropped_*` and
`reject_mode_query_dropped_bound_wrong.cpp` are expected to keep category and line (another rule reports).

**Commit 1: the pin.** *edg-backend-B:* the fork's `cerastes` fast-forwarded to `F`'s tip (`git -C C fetch .
cerastes-keep-written:cerastes`), **the owner asked at once to push it** (`git -C ~/Documents/compiler push
cerastes-verifier cerastes`; until then the guard says NOT YET PUSHED and the handoff names the push before cerastes's
`main`); `third_party/edg`; `scripts/edg_tree.py check`; record 0001's entry; the `#error` guard for the feature macro;
`internal/il-inventory.md`. No reader changes: the regeneration differs from the base only by T-I's list. **Audit (Opus, 30 min).**

**Commit 2: the positive rule** (C1 to C3, C6). *edg-backend-C* (holds `encode.cpp`, `annotation_checks.cpp`): C1 in
`constant_as_written`; `FrontEndsOwn`, `AtCaseLabel` and the zero rule go as T-O allows; C2; C3 beside `reject_bounds`;
C6. *test-mutator-B:* **every row of `wrong-programs.md` is a must-fail test at the end:** 45 new ones under
`tests/scalar/negative/` (one function or file a row, the row's name in a comment), the 17 that exist checked,
`open-1616/`'s five among them; the miss path of D3 (iv); must-verify: the enumerator form, `(16)` from a macro as a
bound and a `case` label, `long x = 3;`, `{}` in each place of `constant_front_end_made_*`, a global's address,
`INT8_MAX`, and R6's ordinary programs (`q015`, `q064`, `q90`, the two headers). **T-W, final** (before the commit): each
of the 62 at the tip with the new rule, and the rule that refuses it. *Proofs:* the regeneration equals Commit 1's
but for tests that T-W and T-O name; the rejection corpus differs by the new tests and by messages only, raw texts
compared; no verified or `error` test is refused (a stop). **Audit E (Fable, `xhigh`, 120 min; the session's one):** a
constant that reaches Viper without C1; each clause against the M-rule it rests on, (d), (e) and (f) with a computed
member, offset or predecessor; the last gate's coverage against T-N and the template arguments; no reader left silent.

**Commit 3: taken back and read.** *edg-backend-C:* C4 (`bound_form`'s operand branch calls the reader that judges a
`sizeof` operand elsewhere); C5 in `pp_events.cpp`. *test-mutator-B:* the three forms of 2002 (`j29`, `j31`, `j32`)
must-verify with a twin each, and must-fail: a run-time bound, a lambda, a library class in such an operand; a pragma
operator whose operand a program macro makes, refused by the event. **Audit (Opus, 45 min).**

**Pages and the close.** *The orchestrator:* `verifying.adoc`, "What is not supported yet" (lines 2014 to 2025 of
Commit 3): the known gap's sentence out, the positive rule in one sentence, `compare`, `noexcept`, the forms that are
back; `error-messages.adoc` if a message changed; record 0084's "As built", 0020's amendment marked where 0084
replaces it; `internal/notes/m6-m7.md` (what the model still owes: calls in bounds, the text gates), `m5.md` (template
arguments), `m8.md` (T-O's leftovers, the driver's check of 2010; "From M5b's pin move": the two owed items out),
`side-sessions.md` (this section out; a line for cxx-library: a system macro whose definition differs between the two
libraries, re-read R6); `plan.md`'s row; `F` and the lane removed. **The full check** once, after the last code change:
propose a joint one with any session that ends the same day; else the fastest machine by the handoff's §4. Split
points: after Step 0 and after each commit.

## 5. Ensemble (Fable twice a session at most, 1401)

- **The orchestrator** (Opus, `xhigh`): record 0084, the bug files, the pages, every briefing at spawn, every commit
  in `W`, `S/orchestrator-state.md`.
- **`advisor`** (Fable): one call, before Commit R. Refused for its limit: Opus reads, and the read is owed.
- **`counsel`** (Opus): the checkpoints (after A0, before each commit, each close), T-C's and T-O's lists, the function
  table, the Sonnet agents' own calls (three an agent a part). Rule text, scope, an `expect:` line and anything unsound go back.
- **`soundness-auditor`**, fresh per round: Fable for M and E (no `model` on the call); `model: opus` for X, P, C, the
  two short audits and every re-read of a fix (30 min, its diff).
- **Sonnet, one owner per file.** Half A: edg-backend-A (`F`, the bug worktrees and their merges, the lane, builds and
  suites), il-analyst (the tables; no source file), test-mutator-A (fork tests of commits 2 and 4, `wrong-programs.md`).
  Half B: edg-backend-B (Step 0, the pin, bootstrap, the full check), edg-backend-C (`encode.cpp`,
  `annotation_checks.cpp`, `pp_events.cpp`), il-analyst, test-mutator-B (`tests/`, doc examples). **No file under
  `src/vir`, `src/viper`, `src/driver` or the lint changes: one that would is a stop.**
- Each agent: reports also to `S/<role>-report-<k>.md`, at most 40 lines back, a state file, replaced at about 350k
  tokens, stops what it starts. Verifier runs on this workstation: test-mutator 6, an auditor 2, the others 4 between
  them; one `run_tests.py` runner; every prover through `memrun`.

## 6. Test budget

| Run | When | Expected |
|---|---|---|
| stock builds and `cerastes-fe` against `F` (old computer) | A0, after each fork commit | built |
| T-U's reproductions on upstream `main`; T-C's throwaway build; T-V's first pass (the pin's `cerastes-fe`, no prover) | A0 | five; the list; the groups |
| the fork's suites, two configurations | all six: the base, after commit 2, the final tip; a bug branch: its suite | as the base but the named recordings |
| T-I and T-V's second pass over tests and examples (no prover) | after fork commit 2; again at the final tip if a later commit touched the folder | T-I's list; T-V empty |
| Step 0's comparisons (no Silicon but for a test whose `.vpr` differs) | half B, once; again after a merge of `main` | every difference named |
| the proofs of Commits 1 to 3 (regeneration, rejection texts) | before each | as §4 |
| new tests through `run_tests.py`, once each; T-W final | with Commits 2 and 3 | at their lines |
| `scripts/run_selftests.py` | before Commit 2 and before the full check | pass |
| `scripts/build_docs.sh`, `static-stages.sh`, `format.sh --check` | each commit with a page or code | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once, at half B's end | green |

No other run. A test lost to the 300 s limit is run alone before a conclusion.

## 7. Questions, stop rules, acceptance, verification

Questions 2011 to 2059. `counsel` first; one that blocks goes to the owner at once by the handoff's §4 (push, text, the
15-minute timer; never the dialog; an existing `expect:` line always waits). **Stop and ask:** a wrong program that
nothing refuses (T-W); a verified or `error` test that the new rule refuses, or a constant of one that T-V leaves
unexplained; a bug that does not reproduce on upstream; a suite result that differs from its base beyond the named
recordings; a need to touch `src/vir`, `src/viper`, `src/driver`, the lint, or (half A) any file of `W` outside the
documents; an `inhale`; anything of another session's; a push or an upstream filing. A finding that fails closed and
is open after three rounds is pinned with a home and committed.

**Acceptance.** *Half A:* the tables, T-V empty, T-W's first pass with no program unrefused; record 0084 filed after
the advisor's read; the fork commits with their tests and recordings, the suites as their bases; Audits M, X and P
passed; five bug files and five branches for the owner. *Half B:* Step 0's table with Audit C and the owner's word for
every flip; the pin; C1 to C6 built, every refusal with a must-verify and a must-fail test; **all 62 programs of
`wrong-programs.md` (the five reports of the owner's prompt) are must-fail tests and none verifies** (1617's programs
of a later report stay stated: the owner, 1617 (a), the cxx-library session); the three forms of 2002 verify; Audit E
passed; the pages say what is refused and what is back; the full check green (or the joint one recorded as owed). The
Fable calls by name in each status entry; sessions used against 2 (4); the cleanup per machine.

**End to end.** `git -C W submodule status` shows `F`'s tip; `build/cerastes verify` refuses each file of
`internal/pending/m5b/p1/probes/open-1616/` and verifies `tests/scalar/array_bound_accepted_forms.cpp`, a program with
`enum { W = 2 * 8 };` and `constexpr int x = W + 1;`, and `int b[sizeof(f(1)) / sizeof(int)];`; `--il_display` of
`dropped_case.cpp` shows an expression behind the label's constant and the field on the literal 2 of `return 2;`; the
Viper of an untouched test (`tests/memory/own_list_loop_dispose.c`) is the pin's byte for byte; `python3
scripts/run_tests.py tests/scalar tests/annotations` passes.

## 8. After approval: this planning session's close (documents only, on `m5b-keep-written`; nothing pushed)

`git -C W merge --ff-only m5b` (Commit 3, `9ee8ac2ba2`, and what `m5b` holds beyond it by then). Then by absolute paths
in `W`: this file as `.claude/plans/m5b-keep-written.md`; `internal/pending/m5b-keep-written/planning/`: the five survey
reports and the cold reads (from the agents' transcripts), `probes-and-prototype.md` with the probe files, the
comparison's list, the prototype's patch and tools, `wrong/` (the 1,208 files of the auditors' probe directories, 5.6
MB, with the inventory), and `handoff-passages.md` (**`internal/handoff.md` is not edited:** S15's session writes the
joined one); a section "The planning of M5b keep-written" at the end of `internal/questions.md` (2000 to 2010);
`internal/notes/side-sessions.md`: the section points to the plan; `plan.md`: the paragraph "Next: the EDG fork
session" becomes "planned, 2 (4)" with the plan's path, within 45 KB; the status entry, first, with the start-up
reading; one commit, no attribution trailer. On the old computer the lane `~/cerastes-lanes/keep-written-proto` is
deleted (the owner, 2001); the scratchpad's copies go with the session. A reply to the two sessions that wrote about
the record number: 0084 is taken here.
