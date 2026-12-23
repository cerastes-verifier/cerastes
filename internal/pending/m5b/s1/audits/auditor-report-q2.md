# Audit Q, the scoped re-read (M5b session 1): `3c2c9532db..m5b-q` (tip `aac8da5bc5`)

Auditor: soundness-auditor (fresh instance), 2026-12-23 04:26Z to 04:40Z. Read only; nothing written outside
`/tmp/claude-1000/s/398352668150/scratchpad/audit-q2/` (probes `p/`, IL dumps, `tools/ilattrs.py`, copies of the tip's
`cpfe`/`cpfe-cp` in `bin/` and of the parent's `cpfe` in `parent/`). No process of mine is running.
Marks: [R] = I ran it or read it in this session; [I] = inferred. `Q` = the worktree `.../worktrees/m5b-fork-q`.

## Verdict
**No blocking finding in the diff. The answers to F1 (and the second hole), F6 and F7 hold; the two accepted cases of
`GH-first-decl-clang-body-ok` are sound under both readings.** Two should-fix items, five notes.
**One thing for the orchestrator to decide (item 2):** in GNU (non-clang) and Microsoft modes an unmarked second
routine of a marked function is constant-evaluated. It is NOT from this diff (same on the parent `3c2c9532db`) and
NOT reachable in the embedding verifier's two modes (clang 21.1.8: one routine, the evaluation is refused), so I
did not count it as blocking; by the letter of the briefing ("a contract is lost silently") it is such a case in
those two modes.
Limit, as in Audit Q: every probe ran on the lane's STOCK build. The verifier's configuration was not run (no such
build); `--no_defer_parse_function_templates --instantiate=used` approximates it (the coordinator's instruction).

## Findings

### 1. should fix (documentation and tests; fail-closed) [R]
**The new paragraph on template bodies names the wrong cause, is wrong about variadic templates, and its "by
default" is a fact of the build, not only of the mode.** `Q/doc/source/ext_intf.rst` 5238-5250,
`Q/src/pending_changes/gh-first-declaration.txt` 32-34, and the lane's report 3 ("scanned at the definition only if
`nonclass_prototype_instantiations` is set or the template is variadic").
- Stock `--c++20 --clang_version=210108` does not scan a body at its definition because prototype instantiations
  are DEFERRED (`defer_function_prototype_instantiations`, `Q/src/cmd_line.c` 5852-5866; used at
  `Q/src/templates.c` 34942-34943), not because they are off: `--no_defer_parse_function_templates` alone gives the
  errors of an undeclared name in a body that is never instantiated (`p/s1.cpp`) and makes both accepted cases the
  Q error (`p/c12.cpp`, `p/c19.cpp`); `--parse_templates` alone changes nothing.
- "(that of a variadic template is scanned at its definition)" is false in the default GNU and clang modes of the
  stock build: `p/s2.cpp` (variadic, undeclared name in the body) rc=0; the variadic forms of the two cases
  (`p/c12v.cpp`, `p/c19v.cpp`) are accepted in clang mode and in `--g++ --c++20`. It is true only with deferral off
  (then also under `--no_parse_templates`).
- "By default": deferral does not exist in a build with `FUNCTION_PROTOTYPE_INSTANTIATION_DEFERRAL_ALLOWED` FALSE
  (`Q/src/host_envir.h` 787-797: `DO_IL_LOWERING=0` with `ALL_TEMPLATE_INFO_IN_IL=1`, or the C++-generating back
  end). That is the embedding verifier's macro set (`cmake/EdgFrontEnd.cmake` 52, 55) [I: read, not built]: there
  the two cases are the Q error, as in strict mode [R with the option].
- `GH-first-decl-clang-body-ok.sft.cpp` line 2 pins a third state (`--no_parse_templates`: accepted with and
  without deferral). No test pins these two texts in clang mode with deferral off (the verifier's reading: the
  error), nor the variadic forms.
Fix: reword the paragraph (deferral; variadic templates deferred too; not in a build without deferral); add the
must-fail twin with `--c++20 --clang_version=210108 --no_defer_parse_function_templates`. The pin move's flips
are made in the verifier's own build, as report 3 already says.

### 2. should fix, or record as a limit (outside the diff's lines; same on the parent; not in the verifier's modes) [R]
**A second routine of a marked function that leaves the attribute out has no mark, and a call through it is
constant-evaluated.**

    namespace N { extern "C" [[edg::r_first_noconst]] constexpr int e(); }
    namespace M { extern "C" constexpr int e() { return 2; } }
    static_assert(M::e() == 2, "");      // --g++ --c++20: rc=0, no diagnostic at all (p/m8.cpp)

Also rc=0 in `--c++20 --microsoft_bugs --microsoft_version=1930` for `p/m8.cpp`, and for the second DEFINITION
(`p/m3.cpp`, `p/m9.cpp` with plain `r_noconst`: only the warning "already been defined"). Same results on the
parent's binary. In `--c++20 --clang_version=210108`: `p/m8.cpp` line 3 "expression must have a constant value"
(one routine); `p/m3.cpp` a hard error.
Why: the evaluator asks `routine_has_no_constant_evaluation_attribute(callee)` (`Q/src/interpret.c` 25324, 25609,
26070, 26618; `Q/src/attribute.c` 4728-4745), which reads the callee's own attribute list;
`check_first_declaration_attributes` knows the other routines of the function (`find_other_c_routines`,
`unmatched_routine`: `Q/src/attribute.c` 4867-4873), the evaluator does not. The diff's
`GH-first-decl-unmatched-ok.sft.cpp` 15-16 records "first marked, second definition unmarked" as accepted, and
`ext_intf.rst` says a later declaration may leave the attribute out and that a call of a function that has the
attribute "on any of its declarations" is not evaluated: for a second routine that is not what happens.
Audit Q's "the other direction holds" was probed on single-routine forms only (`x21`, `x30`, `x31`).
Not determined: the base `c7c4769bca` (no binary run; the code read is not Q's). Fix, any of: the attribute must
be repeated on a declaration that makes a second routine (the error, in doubt); the evaluator consults the other
routines; or `ext_intf.rst` states the limit for the GNU and Microsoft modes.

### 3. note (tests) [R: read]
The F6 check (`Q/src/attribute.c` 1871-1875) and the F7 change (6571-6582) have no test that fails on the parent:
F6 cannot have one without an invalid registration compiled in, and report 3 says F7 was not reproduced. F7's path
is exercised for equality by `GH-decl-list-attrs*` and by my comparison below.

### 4. note (F7; not reachable with a valid registration) [R: read]
Told by name, an attribute that the front end itself defines under a registered namespace and name would now be
dropped from the later declarators (it is never `ak_registered`: `scan_attribute`, `Q/src/attribute.c` 4223-4231,
asks the registration only when the front end has no description). Registration refuses such a name
(1846-1849, `is_static_attribute_in_namespace`; the reserved namespaces 1823-1831), and `check_registration` is an
internal error (1571-1590). Not determined: that `get_attr_descr_for_attribute` (2432-2502) can never match a
registered `ns::name` by a path the registration check does not see. Settles it: an assertion in `scan_attribute`
that a described attribute has no registration.

### 5. note [R]
`Q/src/decls.c` 10243-10248 records the earlier routine for every `linked_redecl_error`, the hard errors too: a
flagged attribute then gets the Q error after EDG's own (`p/m2.cpp` in `--g++ --c++20`: three errors). Harmless.

### 6. note [R]
A C++ overload of a builtin with another signature stays a first declaration (report 3's "your call"):
`p/u8.cpp` in clang mode: the earlier call stays bound to the builtin's own routine (`static_assert` of it
passes), the marked overload is refused in a constant expression. The marked routine was never evaluated before.
The builtin's own signature is the Q error (`p/u9.cpp`).

### 7. note: not determined [I]
`microsoft_specialization_redef` (`Q/src/decls.c` 10082-10101, MSVC 6.0 bugs) reaches the same new block
(10239-10248) by reading; not probed. Function-template redeclarations (`Q/src/decls.c` near 11547) were not read
for a warn-only path that makes a second template. Settles it: a probe in `--microsoft_bugs
--microsoft_version=1200`, and a read of `decl_routine`'s template twin.

## The briefing's questions
**(1) F1 and the second hole (`aaf0debff5`): yes, and no ordinary first declaration is refused.**
- The bit is not unset; the declaration records the earlier routine (`dps->unmatched_routine`), which counts as
  another routine of the function. Same effect. Reset per declarator (`Q/src/decls.c` 319) [R: read, and `p/u2.c`,
  `p/u3.c`: `[[edg::r_first]] long fresh(long), __builtin_abs(long), fresh2(long);` gives ONE error, and the later
  repeats on `fresh` and `fresh2` are accepted, so both got the attribute].
- Paths that warn and make a second routine, by reading `decl_routine` and
  `create_external_symbol_for_linked_entity` [R]: (a) a builtin hidden by another type, C (`decls.c` 8439-8444):
  error now in `--c23`/`--c17` with `--clang_version=210108` and `--gnu_version=150000` (`p/u1.c`, `p/u5.c`: four
  builtins); (b) Microsoft bugs, second `extern "C"` definition (5197-5203): error (`p/m2.cpp` three namespaces,
  `p/m4.cpp`, `p/m5.cpp`; `p/m2.cpp` is ACCEPTED on the parent); (c) `extern "C"` in two namespaces, GNU and
  Microsoft (4943-4959, 5129-5135): `find_other_c_routines`, unchanged; (d) superseded externals (10375-10398):
  the bit stays unset, unchanged; (e) GNU inline replacement (9886-9930): the routine is copied with its
  attributes and the declaration is a redeclaration; (f) a function against a variable (5011-5031): no earlier
  function. Item 7 lists what I did not settle.
- The mark is accepted on a second routine only when another routine of the function has it, and the first
  routine can only have it from its own first declaration, so a marked routine is never one that was used [I
  from the read; `p/m6.cpp`].
- Not refused: `p/u6.c` (C: repeats, static, block extern then file scope, declarator lists, inline, `abs`,
  `strlen`), `p/u7.cpp` (overloads, `extern "C"` in namespaces, members, templates and specializations, `abs`
  overloads; also with deferral off), `p/m7.cpp` (Microsoft bugs mode): rc=0 each. The lane's `-ok` files pass.
**(2) F7 (`f663999699`): no attribute dropped or given twice.** `p/l4.cpp`, `p/l4.c` in the two clang modes,
each routine's attribute list read from `--il_display` (`tools/ilattrs.py`): two attributes of one name are on
every declarator twice, as written; a `using` prefix; `[[deprecated]]`, `gnu::cold` and `__attribute__((cold))`
passed on once; `edg::r_fn` beside `other::r_fn` (the unknown attribute itself is not kept in the stock IL, so its
copy was not observed); a must-match attribute the first
function already has (the later declarators get it once); members, static members, block scope; the attribute
after a declarator's name stays on that declarator. **The lists are identical on the parent's binary and on the
tip.** After the Q error on the first declarator (`p/l2.cpp` line 8) the later declarators have the attribute
(their repeats are accepted; one error). The name test agrees with what `scan_attribute` decided (4219-4231),
but for item 4. Attribute namespaces have no aliases; the name is recorded as written (4126-4152).
**(3) F6: correct.** A valid target without `|` is one code, and the first is `r` (1871-1875 after
`registered_target_is_valid`, 1673-1729, which is checked first and is fatal); `r:+m!` forms still pass. The three
test attributes with the flag are `"r"`. Not reproduced: the lane's temporary `r|v` registration (no build made).
**(4) The two accepted cases: yes, no constant evaluation can precede the mark; both readings are sound.**
- Reading A (body not scanned at the definition: accepted). Acceptance needs the instance (`decls.c` 9480-9484)
  or the routine (10369-10403) to be new at the mark, and nothing can evaluate a function that has no routine.
  Probes in `--c++20 --clang_version=210108`, also with `--no_parse_templates` and with `--instantiate=used`:
  the mark is accepted and the later evaluation is refused (`p/q1.cpp`, `q3`, `q7g`, `q7i`, `q9`: a
  `static_assert` inside the body, scanned after the mark, is refused too); an instantiation, an initializer
  that is constant-evaluated, a default template argument, an array bound, `noexcept`, a requires-clause, a class
  template's member declarations, a variable template or a generic lambda before the mark make the marked
  declaration an error (`q2`, `q4`, `q5`, `q6`, `q7a` to `q7f`, `q7h`, `q8`; mostly EDG's own "explicit
  specialization must precede its first use", after which the attribute is not attached; under
  `--no_parse_templates` `q7f`'s mark is accepted and its initializer is then refused).
- Reading B (deferral off, the verifier's configuration by reading): the body is scanned at the definition and
  the mark is the Q error (`q1`, `q3`, `q9`, both cases of the file, their variadic forms). Stricter; it refuses
  two valid programs, as `z20` does.
- With deferral off: the 34 cases of `GH-first-decl-clang` each give exactly the one Q error; the 5 of `-clang-ok`
  and the 4 of `-ok` are accepted; the 2 of `-clang-body-ok` (without the file's `--no_parse_templates`) are the
  Q error.

## Reproduced [R]
- The 19 `GH-first-decl*` and `GH-decl-list-attrs*` files on a copy of the tip's `cpfe` (`tools/sft2.py`): 0
  failures (160 cases).
- Fails on its parent, `aaf0debff5`: on the parent's `cpfe`, `GH-first-decl-unmatched-c` 6 of 9 accepted (cases
  1, 2, 4, 5, 7, 8), `GH-first-decl-unmatched` 2 of 2; the two `-ok` files pass on both. The lane's numbers.
- `il_def.h` unchanged over the four commits; no `cerastes` string in the diff; four subjects end in `[GH #?]`; no
  trailer.
## Not reproduced
`cpfe-cp` runs; the 112-file regression; the cherry-pick trial onto `81af5f444b`; the F6 temporary registration;
anything in the verifier's own configuration; EDG's harness.
