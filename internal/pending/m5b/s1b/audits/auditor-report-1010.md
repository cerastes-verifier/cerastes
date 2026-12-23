# Audit 1010 (M5b, the owner's answers): the pin at 76cfd06573; question 747's refusal beside S16's code

Auditor: soundness-auditor, one round, 2026-12-23 14:17Z to 14:47Z. Read only: nothing written in any repository; everything of mine
is under `/tmp/claude-1000/s/398352668150/scratchpad/audit-1010/` (`A` below): probes `A/p/`, outputs `A/out/`, `A/run.sh` (both
binaries through Silicon, one at a time), `A/tri.sh` (both binaries with `--timeout=1`: rc 2 = refused, rc 3 "Silicon did not
finish" = accepted), `A/fe.sh` (a frozen front end with m5b's own `build/env.sh`), fork sources of three commits (`A/src-*`).
No process of mine is running. Advisor not called. At most one verifier run of mine at a time (two for about 100 s).
Marks: [R] = ran or read in this session; [I] = inferred. `W` = the m5b worktree, `C` = the fork clone, `S` = `W/build/m5b/s1b`.
**This file is the report.** `S/auditor-report-1010.md` appeared at 14:43:24Z as a copy of this file's first complete text; I did not
write it (I write nothing in the repository). It lacks the corrections made since: finding 3's wording, the count of call sites,
two line numbers, one more commit in finding 6.

## Verdict
**No blocking finding. Both parts pass: 2 should-fix items on documents and tests, 1 should-fix on the session's evidence tooling,
6 notes.**
- Part 1: on `bin-new` no program was found in which a contract or a marker reaches a declarator it must not have, is given twice
  with an effect, or is lost. Every wrong program that `bin-base` verifies through the hole (6 forms, each run through Silicon:
  rc 0 "verified") is refused by `bin-new`. No program refused by `bin-base` is accepted by `bin-new` (about 60 programs of mine;
  the session's table has 166 with the same answer).
- Part 2: no call of a function without a body and without a contract was found that `bin-new` accepts (about 60 call forms).
  The join has no shared lines: S16 changed `src/vir/lower.cpp` and self-test cases only, 747 changed `src/backend/encode.cpp`
  only, and m5b's `encode.cpp` is byte for byte 036bf98a's.

## Findings

### 1. should fix (record; the defect's reach is understated) [R]
`W/internal/decisions/0007-edg-attribute-registration.md`, "Amendment (2026-12-23, M5b)", the sentence "It needed all of: the
leading position, two declarators, the first already declared with the same contract, and another clause on the second (without
one the call is refused, `call_without_contract`)". Two more forms verify on `bin-base` (Silicon, rc 0), and a third follows from 747:
- **the second function defined in the file, no clause of its own** (`A/p/t5b.c`):

      void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0);
      CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0) void aa(void), bb(void);
      void bb(void) { }
      void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g)) { g = 0; bb(); CERASTES_CHECK(g == 0); }

  `bin-base`: "verified (2 functions)": `bb`'s body is checked against no contract and `caller` calls it with `g == 0` against the
  written `requires(g > 0)`. A function with a body is never asked for a contract, so "another clause" is not needed.
- **a function declared through a typedef** (`A/p/m8.c`: `typedef void fn_t(void); ... <leading contract> fn_t aa, bb;` with `bb`
  declared before with `ensures(1)` only): `bin-base` verified. (The fork lane's report 1 names this form too.)
- [I] on `main` before 747, a structure or a marker in the second function's signature also stood in for "another clause".
`bin-new` refuses all of them (`contract_not_after_parameters`, or EDG's #3607 "does not match"). Fix: reword the sentence as the
example it is, and name these forms.

### 2. should fix (tests; invariant 2 is met, the rule's other sides are not pinned) [R]
- The four must-fail tests (`W/tests/annotations/negative/prefix_contract_later_declarator{.c,.cpp,_decreases.c,_third.c}`) all
  use the "another clause on the second" form.
- The must-verify twin `W/tests/memory/contract_each_declarator.c` / `.cpp` has no leading attribute at all: it verifies on
  `bin-base` and `bin-new` alike (rc 0 both, `A/out/batch1.log`), and so does its negative (`precondition` at L19 on both). It is a
  sound twin for the mutation, but no test of the fork fix.
- Not pinned by any cerastes test, each run here: (a) the body form of finding 1 (`A/p/t5b.c`, `t5.c`); (b) the typedef form
  (`A/p/m7.c`, `m8.c`); (c) **the accepted side**: a leading contract in front of a list in which every function has it already
  (`A/p/b5.c`: accepted by both binaries, and the caller's `g = 0; bb();` is `precondition` on both, rc 1) - the one accepted
  program whose meaning goes through the path the fix rewires; (d) a variable or a pointer to function later in the list
  (`A/p/o2.c`, `b8.c`: EDG #1835 "does not apply here" on `bin-new`).
Suggested: (a), (b) as must-fail, (c) as a must-verify with its must-fail twin.

### 3. should fix (the session's evidence tooling; already acted on while I wrote) [R, the cause I]
`S/bin-new/cerastes-fe.sh` line 15 read `ROOT=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s16` (read at 14:20Z; the
file was deleted at 14:43:38Z, after the first text of this report). The "new" wrapper took S16's `build/env.sh` and S16's
include directory for a front end built for m5b's tree. `S/diff/new-list.log`: `{'0': 79, '2': 9838, '4': 143}` against the
base's `{'0': 9063, '2': 854, '4': 143}`: 9,000 more files refused. The cause is inferred from the mirror case, which I ran:
`bin-base/cerastes-fe` with m5b's `env.sh` refuses every file that includes `<cerastes.h>` ("the macro "CERASTES_H" cannot be
defined here", one error for each macro of the header). I could not run the wrapper itself any more. The orchestrator re-ran
the listing on m5b's own tree (`S/diff/new-own-list`; its log, 14:26 and 14:32), and I reproduced that comparison (below).
What is left: `S/bin-base/cerastes-fe.sh` is still there and is right only with S16's tree; `S/leading-table.md` says its
programs have no include, so it should not be touched by this [I: by its text, not rerun]; the differential's record should
say on which tree each binary ran. The `cerastes verify` binaries have their paths compiled in and are not affected: every
result of mine comes from them (and from `A/fe.sh`, m5b's environment, for `bin-new`'s walker).

### 4. note (behaviour changes from accepted to refused; none is an over-refusal by the amendment's rule) [R]
Programs `bin-base` accepts and `bin-new` refuses, beside the hole itself:
- `A/p/b6.c`, `b9.c`: the list, then a later declaration or definition of `bb` with `ensures(1)` only: #3607 at that declaration.
- `A/p/b7.c`, `m8.c`: `bb` declared before with `ensures(1)` only: #3607 at the list.
- `A/p/o2.c`: `<leading contract> int aa(void), v;` with `aa` declared before with it: #1835 for `v` (twice). `bin-base` accepted it.
- `A/p/b8.c`: `..., (*fp)(void)`: #1835 (`bin-base` refused it for the type).
- `A/p/b1.c`, `b3b.c`, `m7.c`: refused by both; the text changes from `call_without_contract` (or `unsupported_declaration`) to
  `contract_not_after_parameters`.
In each the text gives the later declarator a contract that its other declarations do not have, or one that cannot stand there.
I found no program that `bin-base` verifies correctly and `bin-new` refuses. The briefing's should-fix class is empty.

### 5. note (by design; listed because the briefing asks where the refusal is skipped) [R]
Calls of a function without a body that `bin-new` accepts with no written `requires` or `ensures`:
- an `owning` parameter (`A/p/c6.c`: verified, rc 0; the caller keeps `a.x == 1 && g == 1` across `sink(p, &a)`; record 0040 item 3);
- `owning` on the function (`A/p/c7.c`: verified, rc 0; record 0047 item 5). A leading `CERASTES_OWNING` in front of a list gives
  it to every function of the list (`A/p/m1.c`, and `m2.c`: `CERASTES_OWNING int *gp, *other(struct pt *q);`, where the writer may
  have meant the variable): accepted by both binaries, as the amendment's rule says;
- `[[noreturn]]` written by the program (`A/p/c12.c`; record 0015 item 4);
- `owning` and `ref_to_uninit` together on the function, no written `ensures` (`A/p/t7.c`: accepted by both; `ref_to_uninit`
  alone is refused, `t8.c`). `encode.cpp` 32853-32854 says `ref_to_uninit` "needs a written `ensures`": with `owning` beside it
  the implied clause serves. **Not determined** whether that is meant (records 0047 item 5 and 0052 item 4 would say); it makes the
  caller's knowledge smaller, not larger, so I did not count it.
In each the caller keeps only what the trusted contract leaves alone. I found no case where `routine_has_contract`
(`encode.cpp` 32834-32877) is true and the encoder states no clause: `owning` on a parameter that is no pointer, a `void *`, a
pointer to an incomplete structure, or on a function whose result is no pointer, is refused at the declaration (`c8*.c`, `c9*.c`,
`t6.c`); two declarations that disagree are `annotation_mismatch` (`c10.c`).

### 6. note (the fork is not pushed) [R]
`76cfd06573`, `23c58997bf` and `13f8ef471b` are on no remote-tracking branch of `C` (`git -C C branch -r --contains`: nothing on the three
remotes; `cerastes-verifier/cerastes` holds `7ca74c058a`). Local `cerastes` = `cerastes-m5b` = `13f8ef471b`, a merge whose tree is
`7ca74c058a`'s (`git diff 7ca74c058a 13f8ef471b`: empty) and of which both pins are ancestors. `S/briefings/common.md` still
gives `cerastes` = `7ca74c058a`. Until the owner pushes, a fresh clone and CI cannot fetch the pin (the orchestrator's log says so).

### 7. note (an EDG internal error, older than this diff, fail closed) [R]
`void aa(), bb(auto x); void caller() { bb(1); }` (`A/p/i1.cpp`, no annotation): "internal error #2656: assertion failed at:
"exprutil.c", line 16063 in generic_cast_operand", rc 3 "the program was not checked", on `bin-base` and `bin-new` alike. Met on
the rescan path (`src/declarator.c` 9035-9036, `src/templates.c` 21432-21433). Not chased. By reading, a later declarator with `auto`
runs `start_secondary_declarator` twice and then captures the written list again from fresh copies of it: nothing lost [I]; the
internal error hides the outcome (`A/p/b19.cpp`).

### 8. note (Audit Q's F7 at the pin) [R: read]
The pin tells "was a registered attribute" by address (`src/attribute.c` 6328, `find_registered_attr_account_entry`); the tip's
test by name (`f348840674`) is not on it. Attributes are allocated in file-scope IL memory (`src/il_alloc.c` 5647-5654) and I found
no free list for them, so an address is not used twice inside a translation unit [I]: the loss F7 describes should not be
reachable at the pin. **Not determined:** that no path of cerastes's configuration frees an attribute before the end of the
unit; an assertion in `attributes_for_next_declarator` would settle it.

### 9. note (a test changed during the audit) [R]
`W/tests/annotations/negative/prefix_contract_later_declarator_decreases.c` was rewritten at 14:20:34Z: a blank line went, the
declaration and its `expect:` moved from L12 to L11. A new file, not committed; the error is at the declaration (run: L11).
The other uncommitted edits of existing tests are no `expect:` lines: `config_read_cpp_isascii.cpp` gets `platform: linux`
(not run on macOS from now on; the test-mutator's reason is that glibc alone defines the macro), two `tests/long` files get
`timeout: 1800`. 747's 11 edited tests change the helper's declaration only (`git diff 849b4b64 12b6ef27`: no `expect:`, `mode:` or
`twin:` line).

## Part 1: what I checked

**The fix at the pin against the fix at the tip.** [R]
- `git -C C diff f6ef17b29e 76cfd06573 -- src`: 77 lines in `attribute.c`, `attribute.h`, `decls.c`, `decls.h`; `il_def.h`
  untouched. `git diff 0fb5ec0fc8 23c58997bf -- src`: the same added lines, none else.
- Compared between `76cfd06573` and `dec7d447a6` (`A/src-pin`, `A/src-tip`): `attach_decl_attributes`,
  `attach_decl_attributes_to_entity`, `start_secondary_declarator`, the two new functions, `reconcile_must_match_attributes`,
  `copy_of_attributes_list`, `find_registered_attr_account_entry`, `scan_attribute`,
  `attach_attributes`, `is_must_match_registered_attribute`: identical text. Every line that names `prefix_attributes` (158),
  `copy_attribute(` (12), `reconcile_must_match_attributes` (5): identical. `clear_decl_parse_state_fields` differs by two
  fields of other series; `decl_routine`, `decl_variable`, `declarator` differ only in upstream's prototype-instantiation
  tests and the `noinline` and intrinsic lines.
- Callers: `start_secondary_declarator` has the same four at the pin (`class_decl.c` 31556, `declarator.c` 9035, `decls.c` 22851,
  `templates.c` 21432); `attach_decl_attributes` the same 22 call sites (5, 7, 1 and 9 in `class_decl.c`, `decls.c`, `func_def.c`, `templates.c`); `attach_decl_attributes_to_entity` is called from
  `attach_decl_attributes` and once for an exception handler's variable (`decls.c` 14884: one declarator);
  `reconcile_must_match_attributes` from there and `templates.c` 7383 (instances).
- The field is cleared with the list (`decls.c` 249-250), never else; every place that assigns `prefix_attributes` is the scan at
  the start of a declaration, the two copies for a later declarator, a discard before any declarator (`decls.c` 21541), or a parameter's own state (`decls.c` 963).
- A first declarator that is a field (`class_decl.c` 21393-21412) captures nothing, so the older copying stays for that list; a
  contract on a field is EDG's error.
- The one difference of substance between the audited tip and the pin is finding 8.
- M4.7's pin: the typedef series reads the attributes behind a typedef's parameter list (`declarator.c` 76-95 at `23c58997bf`:
  only the first declarator of a typedef), not the leading list; by reading the two do not meet [I]. **Not run with cerastes**
  (no cerastes binary of that pin; M4.7's tree is another session's). The lane's 43 stock probes: not rerun.

**Programs through `bin-new` and `bin-base`.** [R] (`A/p/`; "base ok" = `bin-base` accepts)
| form | base | new |
|---|---|---|
| the record's example, C23, the `.c` as C++20, the `.cpp` (`a1.*`) | verified, rc 0 (Silicon) | 2 x `contract_not_after_parameters` |
| `_decreases.c` (C23, C++20), `_third.c` (C23; C++20 accepted, not run to the end) | verified, rc 0 (Silicon) | refused |
| `aa, aa, bb` (`b2`); `extern __attribute__((unused))` (`b10`); namespace (`b14`); `extern "C"` block (`b15`); `static`, both defined (`t4`); five declarators with `(bb)`, `*aa` twice (`t3`); `decreases` (`b11`) | accepted | refused (position) |
| body form (`t5`, `t5b`); typedef form (`m8`) | verified, rc 0 (Silicon) | refused |
| second declarator without a clause (`b1`); at block scope (`b3b`, `b3c`); typedef, `bb` new (`m7`) | refused | refused |
| leading `requires` and trailing `ensures` on `aa` (`b4`) | #3607 | #3607 |
| every function has the contract already (`b5`) | accepted; `precondition`, rc 1 | the same |
| contract after the declarator's name, on `aa` alone (`m6`) | accepted | accepted (it belongs to `aa` alone; `bb` keeps `ensures(1)`: right) |
| after the type specifier (`m5`); block scope with a trailing clause (`b3`, `b18`); `for` init (`b12`); first declarator a variable (`b13`) | EDG error | the same |
| friend list (`b16`): #1885; member list, static (`b17`), in a class template (`t1`): position | refused | refused |
| the fork's `-ok` case 2 in cerastes's spelling (`o1`): EDG now accepts the third line | #3607 | position at the list: still refused |
| leading `pure` over two functions, also with the first marked before (`m3`, `m4`); leading `owning` (`m1`, `m2`) | accepted | accepted |
| ghost: `CERASTES_GHOST(int before = y, twice = y + y)` (`g6`, `g7`) | #3617; `twice` is spec-only (#3628 at its use) | the same |
| ghost code that redeclares (`g2` to `g5`) | #1835 | the same |
Walker listing on `bin-new` (`A/p/w1.c`, C23 and C++20; `pure`, a leading `requires`, `[[deprecated]]` over `aa, bb, cc, aa`
with `aa` declared before): `bb` and `cc` each have `deprecated`, `pure`, `requires` once; `aa` keeps its first `requires` and
gets `pure` and `deprecated` once per declarator; nothing twice on a new function.

**The session's differential, as far as I reproduced it.** [R]
- `S/diff/base-list` against `S/diff/new-own-list`, worktree paths made equal: 10,060 listings compared, **11 differ** (the 11
  tests 747 edits), 28 only in the new tree (the new tests). So no function of the existing corpus gains or loses an attribute.
- `S/diff/base-rejections.txt` against `new-rejections-own.txt`: 25 lines more, all of the new tests; no other line differs.
- `S/diff/vprdiff.log`: 41 "only in base" = 22 (747's 11 tests, two modes; each is edited in `849b4b64..12b6ef27`, none is a test
  S16 added) + 19 vlibc fixtures (the binary reads only its own tree); 3,754 "differs: vpr.map". I compared 94 of those (every
  40th): the `.vpr` is identical and the map differs in the worktree path only. Not rerun: the regeneration itself, the 19
  fixtures on m5b's tree, the other 3,660 maps.

## Part 2: what I checked

**The join.** [R] `git diff --stat 6444c041 849b4b64 -- src`: S16 = `src/vir/lower.cpp` and `src/viper/selftest*`; `git diff
036bf98a 12b6ef27 -- src/backend/encode.cpp`: empty (the same hunk headers as on its own base). S16's new readers ask whether a
function has a body (`cf_->body`) and read its `ensures` sites; they do not decide whether a call is allowed.
**The call path.** [R: read] One place makes a general call, `b_.call(f, ...)` at `encode.cpp` 25816, with `f` from
`callee_for_call` at 25602; the two other users of `callee_for_call` are the cast of a bodiless call (25228-25230) and the lemma
call (33975). `callee_for_call` (32996-33016) tests `bodiless_callee_usable` (32975-32994) for every callee without a verified
body, whether or not the run loop made its function early; `function_of` (10060-10070) only returns what exists. Before it: a
call in a contract or annotation is `application` (a `pure` function: needs a body, `c14b`, `c14c`), `predicate_use` or a
refusal (25574-25585); a lemma and a spec function are refused; `heap_call` (25596-25599) has its own test
(`heap_routine_usable`, 31561-31573: vlibc's trust), read, not attacked. The other users of `fns_` (13278, 19053, 40756, 44645-
44897) take functions that exist; none makes a call.
747 against the order before it: stricter at every step but one, `owning` on the function, which was accepted before through the
early-made function (`c7` accepted by `bin-base`).
**Programs** (`A/p/c*.c`, `d*.c`, `t6` to `t8`; `bin-new`): `call_without_contract` for a pointer to a structure (`c1`), by value
(`c3`), a pointer to a pointer (`c4`), a structure result (`c5`), `decreases` alone (`c11`), `must_init` and `ref_to_uninit` alone
(`c2`, `c2b`: with `unsupported_annotation`), a default argument's call (`c23.cpp`; `bin-base` accepts it), a C++ `operator==` (`c22`),
block scope (`c13`, with `unsupported_declaration`), 14 expression places in one file (`d1.c` lines 5 to 18: loop and `if`
conditions, `?:`, a subscript, an argument, a structure and an array initializer, `return`, a cast to `void`, the comma, a compound
literal, `switch`, `+=`, a `for` init; `bin-base` accepts all 14), `__builtin_memcpy`, `__builtin_memset`, `__builtin_unreachable`,
`__builtin_trap`, `__builtin_abs` (`d2.c`), a parenthesized callee and a call inside a wrapper with a body (`d5.c` lines 11, 12).
Refused in another way: a member function, a member operator, a constructor, a conversion, a destructor (`c17` to `c21`:
`unsupported_declaration`), a global's and a `static` local's initializer in C++ (`c15`, `c16`: dynamic initialization), a
template, a lambda, a pointer to function, `_Generic`, a statement expression, `?:` between functions, `(*f)(...)`, `(&f)(...)`,
`__builtin_choose_expr` (`d3.cpp`, `d5.c`: `unsupported_*`), a `pure` function without a body in a contract and in a loop invariant
(`c14b`, `c14c`), in code (`c14`: `spec_call_in_code`).

## Reproduced / not reproduced
Reproduced [R]: `bin-new` is `W/build/cerastes` and `cerastes-fe` (md5 equal), `W/third_party/edg` at `76cfd06573`; the record's
example and its claim for C23 and C++20; the comments of the four must-fail tests ("reported as verified" before the fix:
Silicon on `bin-base`, but `_third.c` in C++20 only as far as "accepted"); the eight new tests' outcomes on `bin-new` (the two
`.cpp` negatives of `contract_each_declarator_requires` not run); the three comparisons of the differential above.
Not reproduced: the lane's stock builds and its 106/120 test files and 43 probes; `leading-table.md`'s 166 programs; "747's 31
test files through Silicon, 109 runs"; any full `check.sh`.

## Not looked at
`src/vir/lower.cpp` itself (S16's Audit A is its audit); `lib_trust`, `reject_redirected_call`, `heap_call` beyond the call path;
M4.7's pin under cerastes; EDG's harness, `cpfe-cp`, modules, several translation units; `doc/` (whether a page should say that a
leading contract counts for every declarator: invariant 8, not checked); macOS.
