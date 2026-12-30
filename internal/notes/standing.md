# Notes for any session (costs, tools, test shapes) and standing notes (act when the code is next touched)

Moved verbatim from `internal/handoff.md` (`git show 2bd31a32:internal/handoff.md`) by the re-plan of 2026-12-04.
The bracketed origin of each note is kept. Read the block your session needs; nothing here is read at session start.

## From handoff §3 (old lines 804–964)

**Any session (costs, tools, test shapes)**

*From the fourth session of M4.5e1e2's continuation:*
- **Tools:** the committed ones are `scripts/box_lane.sh`, `regen_vpr.py`, `vprdiff.py`, `rejections.py`; the
  fourth session's scratch is under `internal/pending/m4.5e1e2e/tools/`, and Part W promoted the lint's
  mutation and set-difference tools to `scripts/lint_mutate.py` and `scripts/lintcmp.py` (question 193; done
  2026-12-02).
  **The scripts behind the audit reports' headline counts were not saved** (`twotable_battery.py`,
  `h1_serial.py`, `regroup2.py`). [fourth session; the planning's survey]

*From the second session of M4.5e1e2's continuation:*
- Costs to shape tests by: a loop that reassigns an owning global's block took 75 to 78 s per harness call
  (both modes) on the box, the false-alarm pin of the reassigned owning member 69 s per mode; `calloc` of
  a structure near the cap about 21 s; a written atom with a moved pointer 28 to 35 s.

*From the first session of M4.5e1e2's continuation:*
- **The sequencing rows have nothing behind them.** For a call that holds a range over structures, a member
  array or a global array of structures, the `unsequenced` rows are the only check (with the rows made
  `assert true`, Silicon verifies the overlap: audit round C1, finding 1, replayed for Part C2's storages).
  They are pinned by C tests and self-test cases per storage; **each new storage or depth of Parts D and E
  needs its own pin pair** (`*_seq.c`, `negative/*_seq_unsequenced.c`) and so do `f__wf`'s ghosts
  (`*_wf.c`, `negative/*_wf_division.c`).
- Costs to shape tests by: each structure local with a member array of structures adds about 45 s to its
  function on the loaded box (six in one `main`: no verdict in 300 s); two `reads_range` over one structure
  type in a function with a loop took 81 s, and its error twin got no verdict in 560 s.
- Mechanics that cost time: the harness cannot pin an exit 3.

*From M4.5e1e2's first session:*
- **Any session that writes tests over arrays of structures:** two-leaf structures and at most two such arrays
  in one function; several `assert false` in one vacuity twin only if no path passes two of them (Silicon stops
  a path at its first failing assert); `box_lane.sh ship` leaves untracked files in a lane (`git status --short`
  there must be empty before a joined proof), and a snapshot name must be fresh for every ship (a re-used name
  fails silently on a non-fast-forward fetch).

*From M4.5e1d (record 0062):*
- the false facts over sums of 3–4 elements take 226–356 s of Z3 on the box against about 30 s on the Mac
  (`tests/long/memory/negative/pure_sum_caller_write_between.c`, `pure_check_local_false_fact.c`, question 285); a
  cheaper unfolding at a `check` would be an encoding change (record 0062 item 7).

**Standing** (no session; act when the code is next touched)
- *From M4.5c2b:* call-site messages for a load-rooted callee place use the callee's spelling (`**pp`), not the
  argument's (`*p` for `&p`); `need_lb` is conservative (any by-name cell write gives every loading place a loop-entry
  snapshot: more case splits, no verdict); a loop moving a pointer between two parameters' objects through a global root
  (`gp`) hits 0040 item 5's swap false alarm like a local pointer does (question 79, M4.8); the existing `.map` texts keep
  `(p->q)->x` for invariant reads through a pointer member (P69's pins), while new load-rooted contract places are spelled
  as written (`Expr::user_spelling`); three S35 contrast fixtures expect `verified` of an unsound form on purpose
  (`s35_n_bodiless_retarget_nocheck`, `s35_o_old_chain_state_postdisjunct`, `s35_f_reads_fact_unguarded`), each beside its
  must-fail twin; `site_guard` reached in a loop annotation with a heap-reading guard is an internal error (unreachable:
  `resolve_written` lowers those guards) [c2b audit 2 N4–N6].
- *From M4.5c2a:* a write by name to a member of a struct LOCAL or a by-value parameter's copy in a loop still reaches
  every automatic place of its field (0043 item 11); globals got the precise rule (record 0044 item 8), locals would change
  existing programs' Viper (completeness only) [c2a]. The lint's `Addr` rule for struct-global rows cannot tell two struct
  types of one shape apart (the `.vpr` names no type on a global; the encoder and `check_program` match the types) [c2a
  audit 2 S4]. A hidden compound-literal local is named by its type's spelling (`(struct S){...}`), not its source text;
  a returned struct's dangling pointer leaf is reported without naming the leaf (`a.q`) [c2a audit 2 N9]. The Error
  messages page and record 0043 item 7 had quoted a copy message ("copies `s`, whose member …") the tool never printed;
  the page now quotes the printed one [c2a].
- *Fail-closed corners from M4.5c1:* `overlap_pairs` compares only the two addresses when both pointee types are equal,
  the `one_type` path filter skips reads-sum terms, `f__wf`'s equal-ghost skip for one root with two paths: complete only
  while types prevent `p == &q->t`, a miss costing Silicon's own error (exit 3), never an assumed fact (record 0043 item
  9) [c1 audit 2 N2]; storing `&p->t` into a cell skips `ptr_use`'s early `WF_S` row, asserted where it is assumed
  [c1 audit 2 N3].
- *By design:* C++17 sequences `g += f()` and `*p = (**pp = 5)` (the right operand first), but 0039's C rule stays in both
  modes [b2a N9, b1c3 N4]; `return p = &x;` and `int *r = &x; return r;` stay accepted (the caller's first use fails
  `lifetime`; questions 65, 70) and EDG's #1056 prints beside an R14 rejection [b1c2]; in an invariant `==` is identity
  with no liveness check [b1c1 note 7].
- *Messages:* `-Dfalse=1` (a program macro over vlibc's contract text) is reported three times, at the platform's
  declarations of `abort`/`exit`/`_Exit`, as "cannot be defined here"; it should point at the command line [d1 audit 2
  note 6]; a `#line` in a vlibc header is reported with the `#pragma GCC system_header` message (record 0046 item 3) [d1].
  `int *volatile gp` is named "volatile int *" [b2a N7]; an `annotation_mismatch` between declarations written
  by one macro names the parameter by position [b1c3]; `cerastes_old(*p)` in a loop invariant is rejected in C as "a
  conversion to or from a pointer type", in C++ as `old_outside_ensures` [b1c1]; rejection texts end "(decision 0012)" or
  "(decision 0037)" where a later record decides them, and the type message still says "only integer types, bool and the
  enumerations … are" [M4.2a–M4.2c, b1a, b1c1]; a block-scope `extern const` naming an internal-linkage C++ constant is
  called "a static local variable" [M4.2b1 note 2]; C's `case -1:` over an enumeration prints 4294967295 [M4.4a note 7];
  `d == (x ? (y, RED) : GREEN)` gives one diagnostic in C, two in C++ [M4.4b1 note 2]; lowering's
  internal-inconsistency diagnostics have no position; two failing `requires` clauses at one call print the same
  message twice (tests choose contracts that fail once) [M4.4d]; prototype `must_init` and definition `ref_to_uninit` give
  two `annotation_mismatch` errors (one per attribute), and two marker errors with one tag on one line collapse to one
  (`reject()`'s de-duplication); the markers' rejections end "(decision 0037)" like every `unsupported_annotation`; an
  unframed post-state read through an alias of a `ref_to_uninit` parameter (`ensures(*q == 1)`, `q == p`) is
  `permission` in `f__wf` and also `postcondition` at the return [b2b].
- *Positions:* with a `continue` in the body, a written atom's back-edge error is reported at the loop statement
  [b1c3 N3]; a loop body without braces likewise (no test) [b1c1 S5]; in C++20 a loop's IL position is its first
  attribute's (P59).
- *Fail-closed checks and their limits:* the memory-order check cannot see obligations that read cells, inline reads, or
  a set that is too large (0039 item 4, 0026 item 4; pinned by the audits' probes) [b1c2]; the termination-set fix was
  not re-audited (smaller sets are the safe direction; `noreturn_call_in_expression_termination.c`) [b1c2]; item 2's
  checks of M4.4c read the placement emission uses, a set computed too large is still invisible (pins
  `call_write_noreturn_divzero.c`, `never_returns_call_divzero.c`) [M4.4c]; `Acc::owner` can point at a dead stack `Full`
  of a then-arm while the else-arm is lowered (safe today; a heap-stable id would be sturdier) [b1c2 note 2].
- *Trusted reasoning checked by counterexample, not proof:* `f__wf`'s added facts (aliasing values equal, a `reads`
  place's post value equals its pre value, `owns` pairs distinct in one clause list) [b1b]; by-name cell checks are
  `permission`, so an encoder bug dropping a cell's permission would read as a user error (a VIR hook could pin it) [b1b].
- *Not re-audited* (the cap): b1c3's second B1 fix (in a contract, every pointer conversion changing pointee
  qualifiers, and `owns`/`owning` of a `const` place, rejected; pinned by `reject_contract_qualifier_*`,
  `reject_owns_const_*`, `reject_owning_const_int.c`) [b1c3].
- *Self-test pins:* the VIR self-test's written-atom cases pin failing rows by index (`fail_only(category, loc, count,
  index)`), so a change in row order breaks them, not a verdict [b1c3]; the VIR mask cases pass with either encoding by
  design [M4.4d round 2 note 10]; `calls_drop_exact_set_hook_off` duplicates `calls_fixed_order_hook_off` (harmless)
  [M4.4d].
- *Lint:* a `Perm` local as a non-first target of a multi-target call is not seen, an invariant's `acc` amount is not
  required to be a `Perm` local, and the "while without decreases" rule reads the first line holding `{` as the body
  [b1c1 note 8, M4.2a note 7]; the lint of `%` and `\` reads only the divisor and exempts the prelude bodies by name (the
  guarantee is structural: `low::mod_pow2`/`div_pow2`) [M4.4d]; `lint_flags` checks the flag on the line after the write
  only [M4.3a note 3].
- *Tooling:* `build/cerastes verify --keep-vpr` with no path writes `<stem>.vpr` into the current directory (P60) [b1c2];
  `mutate.py` does not mutate namespace-scope initializers, a literal mutated past `9223372036854775807` changes type,
  `--list` is slow under load, a mutation wrapper's cap must stay above the driver's `--timeout` (or Silicon processes are
  orphaned), `drop-complement` on a C++ destructor and `swap-bitwise` on `(T)&x` give stillborn mutants [M4.2b1 note 7,
  S3 note 2, M4.2a note 6, M4.4b1 notes 4, 7]; the walker oracle cannot tell an orphan closure copy from the used one, a
  phantom `on type <unnamed>` line could pass, and it lists neither a first declaration's own attribute after the
  parameter list nor one on a template definition [M2 audit B note 6, M4.4b2 note 5].
- *Driver and platforms* [S5]: `posix_spawn_file_actions_addchdir(_np)`'s result is not checked and Silicon is given the
  relative `program.vpr` (passing the absolute path removes it); `LC_ALL=en_US.UTF-8` may not exist on a bare Ubuntu;
  C++'s `assert((bool)x)` loses the user's cast on Linux, `assert(E::b)` with a scoped enumeration compiles only under
  glibc; `__thread` and the x86 GNU attributes are accepted on Linux only (0031 item 7); a hand-written
  `((void)sizeof(x++), x) ? (void)0 : __assert_fail(…)` on Linux matches and verifies (sound; require the `sizeof`'s
  operand to be a call of `__assert_single_arg`); the glibc matcher's near misses can only run against glibc
  (question 59).
- *Recognition by name or shape:* `assert` by its macOS expansion and `__assert_rtn`; the character-literal trigger
  compares VIR type names (`int_kind` would be sturdier) [S3, M4.4b2 note 3]; the noreturn trust checks a routine's first
  declaration (source sequence lists, on since M4.4b2, can now make it exact, and the libc table's "declared only in
  system files") [M4.2a note 1].
- *Fail-closed corners and unreached guards:* `names_object` false on an unknown node kind; a C case value of an unknown
  shape; defensive branches with no test (M4.1's undetermined `break`/`continue` target, a non-integer scrutinee, a case
  value of another type; a declaration directly in an unflattened generated block; a `cerastes::` attribute on a label;
  `comparison()`'s raw operands of two enumerations; "an enumerator whose enumeration this version cannot find";
  `enum_case_value`'s constant without `expr`; the exit-3 paths for emitter problems and "encoded twice", only
  `--selftest` sets the flag) [M4.1–M4.4a].
- *Accepted shapes worth a test:* `0 && (x = 1)`, `1 || x++` (folded, rejected); `assert((note(x), x >= 0))` (rejected by
  `check_program`); `decltype(x++)` (accepted, clang warns); a `_Noreturn int main` in C23 (only C++ tested); a typedef
  whose first reason is not an array is rejected only at a use; `_Static_assert(1.5, "")` names its type in C but not in
  C++ [M4.3a, M4.2a, M4.4b2]. Not pinned: a bare `p;` with `p` dangling reports `lifetime` (EDG's #174, and #550 in C++,
  keep it out of `error` tests; the `(void)p;` twins pin the rule) [b1a].
- *Costs to watch:* liveness checks at every pointer use cost about 1.5–1.7× time and text on S26's scale program; deep
  `^` mask chains are fast to depth 32 for range claims, identities only to the measured depth (0027 item 4) [M4.5a].
- *EDG, not chased:* in C23, `typeof(*cp)` for a `const int* cp` drops `const` (P53; harmless for `cerastes_old`) [M4.5a].
- **Lint:** `owner_assignment_ok` admits `held_X := <x> != null` anywhere. This is harmless (audit round 2 on C/D,
  N2), but it is a place where a later rule could be tightened. [d2b2a]
- **Toolchain-dependent facts found:** EDG's CMake takes `EDG_BASE` from the building compiler (bootstrap names the clang
  base); EDG's clang-18 emulation differs on eight tests (record 0053 item 11); with clang 18 and 20 vlibc's `<stdlib.h>`
  shim meets glibc's declarations with an incompatible linkage through libc++'s `<coroutine>` (question 170); glibc
  2.39 has no `__assert_single_arg`, the C23 one-argument `assert` the encoder matches (0031 item 5); ShellCheck 0.9.0
  (Ubuntu 24.04) adds SC2015. [S8]
- **Argument order:** GCC evaluates a call's arguments in another order than clang; `f(g(x), std::move(x))` lost
  `x` in the GCC build (`vir.cpp`'s builder, fixed). The GCC-built profile now catches such code, and clang-tidy's
  `bugprone-use-after-move` finds it on any compiler (the audit ran Homebrew's clang-tidy 23.1.1 over all 29 TUs of
  `build/cmake/compile_commands.json`: only the two fixed lines); a lint step would need a pinned clang-tidy. [S8 audit]
- **The position map accepts a row without a file** (`src/viper/posmap.cpp:25` stops the run, exit 3, only for a row
  without a line or column): adding `e.file.empty()` (and an empty `note_file` when there is a note) would make a lost
  file fail safe on every compiler, must-verify tests included (invariant 7). Not done in S8: the VIR self-test's
  synthetic programs may have rows without a file, so it needs a full-suite run. [S8 audit, should-fix 2]
- `include/cerastes.h`'s fail-closed `#error` (the cerastes front end without its attributes, record 0008 item 2) is
  one line again under `clang-format off`, now at line 42 (was 40); no test reaches it (reviewer round 1 S3). [S7]
- **Stale fact found, not fixed:** 0005 item 5 still describes the upstream-only submodule guard that 0009
  superseded. (`register_attributes.h` no longer counts the attributes; `plan.md` §0 now marks `internal/soundness/`
  as M5's.) [S6]
- **`examples/dev/`** is in the policy lists but has no files: the developer guide quotes test headers in `text` blocks
  (0049 item 5). [S6]
- **A suspected defect of the closure pass, inferred by a survey, not run** (fail closed): `close_source` returns
  when it merges a clause the user wrote (`src/backend/encode.cpp:7476-7494`), which would drop the closure clauses
  of the same atom's other owning members (two owning fields and one written clause: the other field's clause is
  missing, so the callee lacks its block or the caller's leak row reports it). M4.5f4's Part A probes it (step A2)
  and pins what it finds for M4.8. Also from that survey: record 0055's text still names M4.5f2 as the home of
  recursive fields (M4.5f4's Flip F2 amends it), its item 7 says a three-level chain carries one level of closure in
  a loop (as built, record 0056 item 7: any depth), and its "covered atoms" are added in the VIR and lowered to
  `true`, not dropped. [the planning of M4.5f4; `internal/pending/m4.5f4/planning/owning.md`, section 11]

## Copied from `m4.8.md` by the planning of M4.8 (2026-12-29): tools and tests, to act on when the code is next touched

Word for word from `internal/notes/m4.8.md` (l. 537, 541, 654, 709, 710); none is in a row of M4.8's plan (`m4.8-triage.md`, section 12).

- **`test_run_tests.NothingLeftBehindTests` can fail under load** ("the child of the tool outlived the run"): once, on clang4, in M4.7 session 7's first full check (2026-12-24, 18:38Z; 5,614 tests ran, this one failed); the case passed six times of six and its class once when repeated in the same container, and neither it nor the runner had changed since session 6. A race in how the test waits, not a finding; its wait should be bounded by an event, not by a time.
- **`scripts/rejections.py` and `rejtexts.py` run `cerastes verify` themselves:** a pin that flips reaches Silicon in them, so run them inside `memrun`.
- **Two lines of `loop_keeps_first`** (the re-read of Audit P, N1, N2): the product `nkeeping * nloops * chunks` as `long long` (a wrap could only admit a slow place), and a comment that describes code that is not there.
- **A test cannot hold a program on which the front end warns** and that verifies or fails in Silicon (question 1562): C's `struct item a[2];` without an initializer. The pair waits in `internal/pending/s15/s6/noinit/` with its `frontend-warning` lines for a session that edits `scripts/run_tests.py`.
- **`scripts/run_tests.py` takes the tool from `build/env.sh`, not from the shell's `CERASTES_VERIFY`:** a run "on a frozen build" through exported variables tests the live one.
- **Question and record numbers given out before M4.8** (from the handoff's §2 step 10, moved on 2026-12-30, word for word): M4.7 used up to 842; M5b's planning used up to 1049, the pin move 1600 to 1617; S12 1119 to 1149, S13 1214 to 1249, S14 used up to 1424; S15 used up to 1562, its session 7 has 1563 to 1599; M4.5e1f used up to 1925 (closed; 1926 to 1949 are free), M4.5e3 used up to 1988 (closed; 1989 to 1999 are free), `m5b-keep-written` used up to 2043 (closed; 2044 to 2099 are free), `cxx-library` used up to 2157, its sessions have 2158 to 2199; the CI side session had 1700 to 1729 and used up to 1716; **S18's planning used 1700 to 1721 too, for other questions**, so name the section with a number from 1700 to 1721; S18's sessions used 1730 to 1738 (closed); S17 used up to 1313. **MA, the assembly lane, has 1800 to 1899:** its planning used 1800 to 1803; A1's planning used 1804 to 1820 and its sessions have 1821 to 1849; A2's planning used 1850 to 1863 and its sessions have 1864 to 1899; A3's planning takes a new range. **Record numbers 0079 and 0080 are reserved for A1 and A2** (0081 is M4.5e1f's, 0082 M4.5e3's, 0083 `cxx-library`'s, 0084 `m5b-keep-written`'s; any other session that files a new record takes 0085 or higher, and if a branch has taken one of the two by that row's start, the row takes the next free number at its Step 0).
