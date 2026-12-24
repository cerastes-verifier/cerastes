# M5b: the EDG fork (the upstream merge, commits Q and R, the owed fork rules) and the pin move

For M5b's sessions (`.claude/plans/m5b-edg-fork.md`) and for the planning of the pin move. The older notes on
M5b are `internal/notes/m5.md` lines 87 to 157 and 216 to 251 and `internal/notes/side-sessions.md` lines 59 to
122; M5b's sessions do not edit those files (the unmerged branch `m4.7` changed `m5.md`): what they learn goes here.

**Sections.** "The planning's facts" (2026-12-22); from session 1: "What upstream changed for cerastes" (table T-U),
"What the pin move changes" (Part E), "Owed by the pin move", "Open audit findings, with homes", "Owed by M5"; from session 2:
"What the fork's events carry" (Parts P and A2), "For M8's list of EDG differences". Each session brings Part E up to its tip.

**The fork's commits of session 1** (local `cerastes`, tip `7ca74c058a`): the merge `81af5f444b`; `dec7d447a6` (every declarator gets
the leading attributes); `3c275f1747`, `e6cd4ebb63`, `e23578b8cc`, `f348840674`, `97e44fa38a`, `0e88768d37`, `e00957e2e3` (commit Q and its
follow-ups); `294ac59c69` (R1); `ecc39582bd`, `1596299dd7`, `acffe48fb3`, `c893f76fb6`, `e5e358c3a9` (R2); `c915b633c1`, `7ca74c058a`
(recordings). On the owner's answers (2026-12-23): the branches `cerastes-1010` (`76cfd06573`, `main`'s pin) and `cerastes-1010-fntype` (`23c58997bf`, for `m4.7`), and the lanes `m5b-744` (`dff5527ddb` to
`990070e2dd`) and `m5b-745` (`a12b846742` to `0496dd9dfb`), all merged into `cerastes`. The lanes' own names, which the reports use, are mapped in `internal/pending/m5b/s1/reports/edg-fork-m-report-2.md`.

**The fork's commits of session 2:** see "What the fork's events carry" and `internal/pending/m5b/s2/reports/edg-fork-m-report-2.md`, `-3.md` (the assembly and the fix-ups after the audits). The branch
`cerastes-1021` (`602e10f496`, `main`'s pin from questions 1021 and 1027 on: the pin before it plus Part I, `--separate_pp_tokens` and Part I without its literal check) and its twin for `m4.7`, `cerastes-1021-fntype`, are ancestors of the tip.

**The fork's commits of session 3** (2026-12-24; upstream's `6c9d69db9f`, notes only, merged as `c0ad499c44`): `268d528b50` (a signed left shift into the sign bit in a build without 128-bit integers), `1fb8e95a7b` (the front end's own `noreturn` raises no event), `ffe55e1e63` (Part C), `97334f0491` (a structured binding in ghost code),
`bba3d6ac3a`, `4f7c76c78c`, `61be6747a7`, `26e955d4da` (Part O), `9b9b68ac0e`, `0905e6a90d`, `0cb1edf820`, `c6f1b39f28`, `c2a98463af`, `3974e59437`, `6cf63d29dd` (the fixes after its audit), and commits of tests and recordings. The rules as built: `internal/pending/m5b/record-drafts.md` 10 to 13; each commit: `internal/pending/m5b/upstream-sections.md`, "Session 3".

## The planning's facts (2026-12-22/23; read only: nothing was built or run)

Fork code is cited at `c7c4769bca` (the fork's `cerastes`, pushed) in the clone
`/home/matt/Documents/cerastes/edg-compiler`. Upstream's tip was read by `git ls-remote` and GitHub's compare of
`7d987c9fcd...5f9fcbce53` (its file list stops at 300 files and is complete for `src/`). A cold reader checked the
cited lines of `attribute.h`, `attribute.c`, `macro.c`, `decls.c` and `error_msg.txt`; nobody checked the 50
commits' content beyond their subjects and file lists.

### F1. What upstream's 50 commits touch (2026-12-07 to 12-22)

- **Source files both sides changed since `7d987c9fcd`** (20, and `Changes`): `c_gen_be.c`, `class_decl.c`,
  `cmd_line.c`, `cp_gen_be.c`, `decl_spec.c`, `declarator.c`, `decls.c`, `decls.h`, `expr.c`, `exprutil.c`, `il.c`,
  `il.h`, `il_def.h`, `il_display.c`, `interpret.c`, `lower_il.c`, `overload.c`, `statements.c`, `symbol_tbl.c`,
  `templates.c`. A conflict is likely in some of them; none was tried.
- **Changed by upstream only:** `cmd_line.h`, `disambig.c`, `exprutil.h`, `host_envir.h`, `ifc_modules_write.c`,
  `il_alloc.c`, `il_to_str.c`, `il_to_str.h`, `lexical.c`, `lower_init.c`, `overload.h`, `pragma.c`, `types.c`,
  `types.h`, `walk_entry.h`, one `pending_changes` note.
- **Changed by the fork only** (upstream did not touch them): `attribute.c`, `attribute.h`, `declarator.h`,
  `error_msg.txt`, `fe_init.c`, `fe_wrapup.c`, `scope_stk.c`, `scope_stk.h`, `symbol_tbl.h`, `templates.h`. Neither
  side changed `macro.c` or `preproc.c` (Parts P and I start on quiet files).
- **The test tools:** `dev_tools/bin/edgy` (+483 lines), `tests/.edgy`, `CMakePresets.json`, `cmake/macro-conf`,
  the workflows, and `tests/expectations` (inheritance of configurations and expectations: `e9ab5f8d5f`,
  `afa3a1f45d`; new macro configurations that CI never built: `cb9b7b6ac5`; `5f9fcbce53` updates the expectations
  of the non-standard configurations). The box tools `run.sh` and `cmp_run.py` were written before these.

### F2. Upstream commits cerastes will meet (by subject; none read in full)

| Commit | Subject | Why it is listed |
|---|---|---|
| `286277e217` | Reject unsafe multilevel pointer qualification conversions [GH #662] | programs accepted today are refused: tests and pages may flip to an EDG error |
| `dba3b930f3` | Make subscripting an array prvalue or xvalue produce an xvalue [GH #430, #440] | the IL's value category of a subscript |
| `9677c87d32` | Generate auto casts to non-class types as written [GH #635] | `auto(x)` casts in the IL |
| `0ab92500fd` | Clear the statement start position when no statement was added [GH #674] | positions: errors point at source lines (invariant 7) |
| `09b7f51abd`, `6c5d71dffc` | the saved logical character count; splice white space after a later position conversion [GH #681, #680] | `lexical.c`: columns and positions around line splices, which record 0074 item 18's rules read |
| `b99e5427e6` | Quadratic time adding pragmas to a function scope [GH #703] | pragmas in a function scope (ghost statements and `#pragma` live there) |
| `5ab4e3931f`, `6def11fe3b`, `cec8742746` | constexpr storage reuse; skipped destructor calls; a constexpr temporary with a destructor [GH #682, #656, #668] | `interpret.c`, where the fork's `RAF_NO_CONSTANT_EVALUATION` check lives |
| `752842c70c`, `06d634f299`, `95ef1c1b1e`, `c132a6f600`, `0e4552feea`, `17ff22e4f7` | pack expansions, type-transforming builtins, alias template packs, dependent `decltype`, concepts across units | templates: M5a's prototype IL |

The 150 commits of the 12-06 merge are in `internal/notes/m5.md` (lines 87 to 157) and
`internal/notes/side-sessions.md`: `e88c89dc43` (expansion statements; the three mismatches), `688bc21c9d`,
`5177d83d23` (record 0018), `8433d662c4`, `#pragma GCC diagnostic` accepted.

### F3. Commit Q's sites

- `attribute.h` 419 to 456: `RAF_ENTITY_ATTACHED` 0x1, `RAF_MUST_MATCH` 0x2, `RAF_NO_CONSTANT_EVALUATION` 0x4,
  `RAF_TYPEDEF_FUNCTION_TYPE` 0x8; 0x10 is free.
- `attach_decl_attributes_to_entity`, `decls.c` 771 to 822. Lines 789 to 807: an explicit specialization of a
  member template of a class template does not reach `reconcile_must_match_attributes`; the attributes come in two
  lists, `dps->id_attributes` and `dps->prefix_attributes`.
- `reconcile_must_match_attributes`, `attribute.c` 4769 to 4868.
- `first_decl`: `decls.c` 316 and 7806 to 10416; `first_decl_of_predeclared_entity` at 10416.
- Messages: `ec_attr_must_also_appear_in_first_declaration` (`error_msg.txt` 1928),
  `ec_bad_attribute_template_substitution` (1949).
- cerastes's side: `src/backend/register_attributes.cpp` 62 to 67 (the gap's comment), rows 100 and 101
  (`predicate`, `pure`: `RAF_ENTITY_ATTACHED | RAF_NO_CONSTANT_EVALUATION`).

### F4. The owed parts' sites

- **P.** `macro.c`: the `_Pragma` operator 6303 to 6321 (`if (macro_depth > 1)` at 6308 leaves it an identifier;
  `scan_pragma_operator` is called at 6317 and defined at 2827 to 2899); Microsoft's `__pragma` 6322 to 6340;
  `counter_macro_symbol` 6341 to 6347 (`counter_macro_number += 1` at 6347, the only increment).
  `RECORD_MACRO_INVOCATIONS`: `lexical.c` 5144, 5349, 9161, 9169; `macro_context` appears 12 times in `lexical.c`
  and 21 times in `macro.c`. Whether cerastes's configuration (decision 0002) can enable it was not checked.
  cerastes's side: `src/backend/pp_scan.cpp` (record 0074 item 18).
- **A.** `spec_only_attribute_stands_alone`, `decls.c` 21581 to 21612; its call 21652 to 21660; the
  `static_assert` branch there refuses only registered attributes (the cold reader: 21658 to 21669).
- **I.** `scan_if_expr`, `preproc.c` 460 to 491, calls `scan_pp_expression` (`expr.c` 54069). `preproc.c` 2312 to
  2342 are `#embed`'s `limit` and `offset` checks, not `#if`. The overflow codes are set in `folding.c` (the cold
  reader names 388, 3066 and 3625; not checked). The driver's lists: `src/driver/verify_main.cpp` 593 to 642
  (`--diag_error=`).
- **O.** `internal/pending/m4.5f3/s2/reports/edg-fork-report-4.md` §5: options P (built) and Q;
  `select_best_candidate_functions` in `overload.c`, about eight sites, 50 to 80 lines and about ten tests; the
  probes `b5a`, `b5b`, `b5c`. The cold read's addition (a mixed set named as an argument) is reasoned from the
  language rules, not run.
- **R.** `src/backend/annotation_checks.cpp` 859 to 893 (`annotation_substitution_error`, today's only net); the
  three tests `tests/annotations/negative/forall_function_template_decltype{,_plain_param,_unused}.cpp` and the page
  example `doc/modules/ROOT/examples/annotations/errors/forall_decltype_parameter.cpp`.

### The machines and the tools at the planning

- **The box** (02:17Z, 2026-12-23): load 64, 218 GB free memory, 487 GB free disk; S16's `s16-check` was running.
  Lanes there: `~/cerastes-e1e2`, `~/cerastes-m4.5d1`, `~/cerastes-m4.7`, `~/cerastes-s16`, `~/cerastes-s8`,
  `~/cerastes-vlibc-shim` (none is M5b's). Images: `ghcr.io/edgcpp/dev-env:latest` (4.39 GB),
  `cerastes-e1d:26.04`. `~/cerastes-edg-suites` of the 12-06 session is gone.
- **This workstation:** docker is installed with no image; 32 threads, 58 GB. `gh` is not logged in (upstream is
  public: `git ls-remote https://github.com/edgcpp/compiler refs/heads/main`).
- **Every tool of `internal/pending/m4.5f3/s2/tools/fork/` names `/home/mborland` paths** (the old computer):
  copies only.
- **The 32-bit gap** (the 12-06 box session): the fork's `GH-*` tests have no expectations for `edg_x86_32` (15
  mismatches at the pin of that day) and `edg_x86_32_cp` (71). The owner, question 1003: measured once, no
  override files.
- **Merges never audited as merges:** `6cd339c21f` (upstream, 12-06; five conflicts), `53fc340af0`, `f60b5cabed`
  (the ghost series), `c7c4769bca` (the typedef series). `git show --remerge-diff` works here (git 2.53.0).

## What upstream changed for cerastes (T-U; il-analyst, session 1, 2026-12-22)

Range: `ec2f12cffa` (base of the pin `f6ef17b29e`) to `edgcpp/main` `5f9fcbce53`: 200 commits (150 in the fork since
the 12-06 merge, 50 in this session's merge; `*` marks those 50). 79 are A or I below, 121 are N. [R] = run or read
this session, [I] = inferred. Probes: `build/m5b/s1/ila/probes/`. Runs so far: the fork's stock `cpfe` at
`c7c4769bca` ("tip": lane R's build, which R relinked at 02:34Z with its own substitution work, so
`p06` wants a re-run on the merged build) and lane R's `pre-e88` build ("old"). "old" is NOT the pin (it holds most upstream
changes before `e88c89dc43`), so the pin's behaviour is from source unless said. No cerastes build existed when it was written (Part E's came later the same night): every
"cerastes today" claim is from the code.

Second run (il-analyst-2, 2026-12-22): the same probes and the 59 test files the merge adds or changes, on stock builds of
the pin (`f6ef17b29e`, built from `git archive`, `ila2/pin-stock`), "base" (`c7c4769bca`, the fork before this merge) and
"new" (the merged `81af5f444b`), clang mode 210108 for the probes. Probes and outputs: `build/m5b/s1/ila2/{p,out}/`. The
tests were run for exit code and `match_regex` only (no recorded-output comparison): on "new" all pass but three `cppbe`
and one `cn` test the script cannot run. p06 on "new" gives the same diagnostics as pin and base [R]. No cerastes build:
no verdict was checked.

### Findings (a decision is owed before the pin moves)

- **F-A, `#pragma GCC ivdep` (`5e001111a4`; wrong-verify).** At the pin, "GCC unroll/ivdep/novector" is EDG warning
  #1675, which verify makes an error (source: the pin's `gcc_pragma` does not know them) [R source]. From the merged
  front end it is silent: IL pragma `"GCC ivdep"` bound to the loop (`ila/p01.ild` 945-995) [R]. cerastes reads no IL
  pragma [R grep]. g++ 15.2 `-O2` honours it: `for (i..) a[i] = b[i] + 1;` with `a == b + 1` prints 4, without the
  pragma 63; clang 21 ignores it (63) [R native run]. So cerastes would verify a meaning the g++ binary does not have.
  An IL-only refusal is not enough: with an attribute between pragma and loop (every `CERASTES_INVARIANT`), EDG drops
  the pragma with warning #607 and no IL entry, while a native build (macro empty) has the pragma directly before the
  loop: g++ prints 4 again (probe `p01b`) [R]. Needed: a named refusal of `ivdep` by text (`#pragma` and `_Pragma`), or
  #607 on these pragmas made an error too. `unroll` and `novector` change no meaning. The unroll argument is now an
  evaluated expression; a spec-only name there is error #3650 and a `RAF_NO_CONSTANT_EVALUATION` call is refused
  (probe `p02`) [R]: no gap for contracts or ghost code.
- **F-B, C qualification conversions (`b342742109`).** `int **` to `const int *const *` in C now warns (#144, #167,
  #513), and verify makes all three errors [R `p07`, `p07c`]. `tests/memory/negative/reject_qualified_pointer_init.c`
  (L13) and `_arg.c` (L18) expect `cerastes-unsupported_expression`; they will get EDG's error: their `expect:` lines
  change (invariant 1: the owner is asked). Fail closed.
- **F-C, expansion statements (`e88c89dc43`, `4614596dd5`).** `template for` needs C++26 or g++ 16 emulation; in
  `--c++20` clang mode it is an error (`p04`) [R]; `cerastes verify` takes `--std=c++20|c23` only and builds its own EDG
  command line [R code]. Not reachable by verify. In `--c++26` (walk mode): spec-only code and a registered statement
  attribute in the body are accepted in a non-template function and copied into each element (IL `is_expansion_prototype`
  plus per-element blocks, `p04.ild`); a registered iteration-statement attribute is accepted on `template for` itself
  (`stmk_expansion_statement`); as an unbraced body and in an instantiated template the fork's errors fire (`p04b`,
  `p04c`) [R]. Owed only if C++26 is ever allowed (M8): the walker and encoder do not know the statement kind [R grep].
- **F-D, element of a prvalue array (`dba3b930f3`*; a wrong fold at today's pin, closed by the merge).** At the pin
  and at base, `make().a[1]` (and `T2{4,5}[1]`) is an lvalue: overload resolution picks `f(int&)` where the merged front
  end, clang 21 and g++ 16 pick `f(int&&)` (`p19`) [R], and `__is_same(decltype((S{1,{2,3}}.a[1])), int &)` folds to 1
  (the merged front end folds 0, both native binaries print 0; `p19d`, `p19c`) [R]. cerastes takes EDG's folded values
  (record 0024), but **no program tried reaches the wrong value** (2026-12-23, a cerastes build at the pin, 14 forms: a
  local, an enumerator, a `constexpr` global, an array bound, a `case` label, the bound of an array type under `sizeof`, a
  typedef, an alias, a member, `if constexpr`, `std::is_same_v`, an overload on `int &` and `int &&` under `sizeof`): each
  is refused, by the builtin's name, the reference type or the system global [R]. A member (`make().m`) is not affected.
- **No construct was found in which a contract, a ghost statement or a spec-only name is now accepted where no fork
  rule or cerastes refusal sees it in C23 or C++20** [I; bounded by what was read and probed].

### Error numbers move

`error_msg.txt` only appends upstream: no message text changed [R diff]. The 22 messages of the first merge sit before
the fork's spec-only messages, so against the pin those move by +22: `spec_only_bad_form` #3617 to #3639,
`redeclares` 3618 to 3640, `in_template` 3620 to 3642, `dependent_statement` 3621 to 3643, `in_constexpr` 3622 to 3644,
`statement_expression` 3623 to 3645, `starts_with_attribute` 3625 to 3647, `name_in_code` 3628 to 3650,
`redeclared_in_code` 3629 to 3651. The attribute messages (3600 to 3616) and all of EDG's below them do not move [R].
The second merge adds no message [R]. To change: `doc/.../annotations.adoc` 1954, 1990 to 1992, 2029, 2051 (invariant
8); `annotation_checks.cpp` 4687 (comment); test headers and `il-inventory.md` (history only). No `expect:` line holds
a number [R grep].

### Changes what the front end accepts or how it reads text, or the IL or a position

"CGN" = whether a contract, ghost statement or spec-only name can stand in or near it.

| Commits | Construct (example) | cerastes today | CGN |
|---|---|---|---|
| `5e001111a4` (I, A) | `#pragma GCC unroll/ivdep/novector` before a loop; IL `pk_gcc_next_statement` | nothing reads it: F-A | argument of `unroll`: fork checks fire |
| `d2a3c083a1` (A) | `#pragma GCC diagnostic push/ignored` no longer #1675 [R `p13`] | refused today only by #1675 | near: yes, no effect on EDG's diagnostics. `reject_pragma_gcc_diagnostic.c` (L8, L13) and `il/m3/p3d_diag_pragmas.cpp` L17 flip; `verifying.adoc` 1857, record 0017 item 2 |
| `b342742109` (A) | C: `q = pp;` adding qualifiers below level 1 warns | F-B | no |
| `286277e217`* (A) | C++: `char **` to `const char **` is an error, not a warning; MSVC/clang < 14 variants | already errors for #144/#167; the assignment form (#513) and a `return` are not in verify's C++ list: the encoder refuses both at the pin (`unsupported_expression`, run on 2026-12-23), the merge's EDG too (#513, #120). `p07b`: warnings #144/#167/#513 at pin and base, errors at new [R] | no |
| `e88c89dc43`, `4614596dd5` (A, I) | expansion statements; new `stmk_expansion_statement`, `iek_expansion_stmt_info`, `a_variable`/`a_scope` bits; diagnostics of structured bindings unified | F-C; C++20 unaffected except shared code (scope_stk, lexical, statements, decl_inits): walker goldens show it | C++26 only: F-C |
| `78f95ecec8`, `fb582edd20`, `0efcf62eb7`, `be1a2e38ab`, `dba3b930f3`* (A, I) | `make().m` and `make().a[i]` are xvalues in clang mode (the pin excluded clang mode, `cmd_line.c`); GNU vector fixes; value-initialized members count as initialized | reads by node kind (`value_member`, `place_address`); base and new IL of `p05` (values only) are the same [R]; `dba3b930f3` changes which overload an element picks and what a trait folds to: F-D | contract may read a member of a call: compare verdicts (`p05`); a trait or `sizeof` in a contract or check: F-D |
| `cec8742746`* (I) | `f({})`, class with constexpr ctor and destructor: a temporary, no longer a constant | pin and base: a static constant temporary (`initk_static`), no destructor anywhere in `f`; new: an automatic temporary with `destructor:` and an `olk_expr_temporary` lifetime (`p10`, stock IL, after lowering) [R]. `collect_class_features` refuses a class with a user constructor or destructor, so fail closed at both ends [I, code] | no |
| `ea7889327e`*, `432d3e2865`* (A, I) | `__thread` variable template instances are now `is_thread_local`; `static thread_local` member templates accepted (were errors, `p09`) | thread_local globals refused (`encode.cpp` 16883) [R]; a member template is refused as a class member [I]. `p09b`: the instance `tv<int>` has no `thread` flag at pin and base and `thread: TRUE` at new; `p09`: error #2501/#2502 at pin and base, accepted at new [R] | no |
| `8433d662c4`, `b85cc47537`, `92d944477f`, `6c38e1f7b1`, `5984bca75c`, `95112a4c2c`, `aa0ed849bb`, `635ba96e58`, `2f08b84f48`, `9a1114759a`, `46ba939329`, `8ea702cd3c`, `6def11fe3b`* (A) | constant evaluation: loops and `case` in constexpr, virtual calls, destruction order, unions, ctor argument order: some folded values were wrong before | EDG's values are trusted (record 0024); a wrong one needs constructs the encoder refuses in the function itself [I]; `p15` checks one at pin vs merged (verdict not run). `6def11fe3b`*: its test's `static_assert`s fail and `cpfe` then crashes on pin and base, passes on new [R] | fork's constant-evaluation refusal moved with `8433d662c4` (audit M1's subject) |
| `92d944477f` (I) | `break`/`case` in a statement expression in a `switch` condition binds to the outer statement | statement expressions rejected [I] | no |
| `a509366347` (A, I) | `0 && ({...})` keeps its backing expression (`folded_statement_expression`) | statement expressions rejected [I] | spec-only code in a statement expression is the fork's error |
| `5177d83d23` (A, I) | `enum E : const unsigned char`: `base_type` keeps cv | `skip_typerefs` before use (`encode.cpp` 43105) [R]; `p12` | no |
| `bb28522c38` (A) | `[[g::x]]`, `[[cl::x]]` no longer count as known namespaces | stricter (#2803, `unrecognized_attribute`); registered namespaces were always exact [R code] | no |
| `85e38dc288` (A) | unrecognized attribute with a pack in its arguments | unrecognized attributes are refused; registered ones give the same errors old and tip (`p06`) [R] | yes, unchanged |
| `4047642c3f` (A) | `inline __attribute__((noinline))` no longer warns | nothing | no |
| `26f285a612` (A) | clang < 17 only: an init-capture is not visible in the lambda header | lambdas rejected (`encode.cpp` 19595); a registered attribute after a lambda's parameters is #1835 either way (`p18`) [R] | name in the header binds outward: refused anyway |
| `182106dd22`, `95f0570b43`, `f5dab52cd4`, `177765bb77`, `fdebe70ce1` (A) | pack expansions and CTAD in generic lambdas | lambdas rejected | pack rules in attributes unchanged (`p06`) |
| `e54ec7aacc`, `dbe57a76bf`, `7183cff086`, `ac9e490741`, `95ef1c1b1e`, `06d634f299`, `752842c70c`, `c132a6f600`*, `0e4552feea`*, `42a7725e55`, `4d11f84cb0`, `fd3fc54746`, `afcd85ae6a`, `209abcf27e`, `7388677f28`, `3071f65c42`*, `26853b0e7e`*, `32f7fb11af`* (A) | templates, deduction, lookup: programs newly accepted or newly refused, or a crash fixed; `42a7725e55` can change the order of instantiations | M5 territory; templates, class hierarchies and range-for are rejected or instantiated as before [I]. `*` commits (`c132a6f600`, `0e4552feea`: error at pin and base, accepted at new; `3071f65c42`: the same; `26853b0e7e`, `32f7fb11af`: their tests give the same results on all three) [R] | no new position |
| `eba08b849a`*, `98ad8824cf`, `4acf7f5674` (A) | trait values: trivially copyable, unique representation, pointer-interconvertible | folded values from EDG [I]; `eba08b849a`*: `__is_trivially_copyable` of a class with a constrained special member is false at pin and base, true at new (its test's `static_assert`s) [R], so a check of the negation was wrong-verify at the pin if the class is accepted [I] | a contract could use a trait; value now right |
| `368d406323`, `ce2359e34b`, `f75ed4b519`, `ee3b38ed5d`, `714c29c174`, `b22bef3043`, `2771129bb1`, `0b8ac368ff`, `d2741fe751`, `4803978d83`, `f20255554a`, `597cded49b`*, `97b3c15ee3` (A) | reference binding and braced casts; new warnings (returning a reference to a temporary's member; `a == b` of arrays in C++20); stricter builtin arguments | warnings pass through; references and these builtins mostly rejected [I]; `597cded49b`*: a `__builtin_clear_padding` case newly an error, one crash fixed (test) [R] | no |
| `4a07a54841`, `63d88409a7` (A) | exceptions in constant evaluation (C++26 or `--set_flag`) | not reachable by verify [R code] | no |
| `77ccaec2d6`, `688bc21c9d`, `9677c87d32`* (A, I) | `co_await` value category; `is_auto_cast` on casts (C++23) | coroutines rejected; the flag is not read [R grep]; `9677c87d32`*: its test passes on all three [R] | no |
| `09b7f51abd`*, `6c5d71dffc`* (I) | columns after multibyte characters or a splice with trailing blanks were wrong | `pp_scan` matches columns (record 0074 item 18). `p11` (`é` identifiers, a splice with a trailing blank): IL positions the same on all three [R]. `gh-681`/`681b` (a comment after multibyte lines): the caret moves right by 2 and 1 at new [R]. `gh-680` (splice with a trailing blank, then a trigraph): internal error #2656 at pin and base, warnings only at new [R]. Three-compiler comparison again (`ila2/cmp.py`, `cols.py`; report 2): no new divergence; the pin's column is wrong and new's right in every differing name (773 of 773) [R] | the scan's subject |
| `0ab92500fd`* (I) | position of the statement after a diagnosed `break` | only in rejected programs; its test passes on all three [R] | no |

Gated to nothing for cerastes (still read): `97871b1ae8`* is labelled IL CHANGE (typeref kinds
`trk_collapsed_*_reference`, `trk_reference_cast_type`) but all of it is under `CREATE_LEXICAL_TYPEREFS`, off with
`BACK_END_IS_CP_GEN_BE=0` [R `host_envir.h`, `EdgFrontEnd.cmake`].

**IL layout and build** (for Part E) [R `il_def.h` diff]: new enumerators inside `a_statement_kind`
(`stmk_expansion_statement`), `an_il_entry_kind`, `a_pragma_kind` (`pk_gcc_next_statement`), `gcc_pk_diagnostic`,
`a_typeref_kind` (at the end), two `sfk_*`; new bits `is_auto_cast`, `is_expansion_*`. cerastes builds with
`-Wall -Werror`, so a switch over one of these without a default needs a case [I]. No new EDG source file and no new
command-line option (`edg_options.inc` stays); `--set_flag` gains `constexpr_exceptions`. `build_date`/`build_time`
became `build_stamp` (cerastes uses neither [R grep]).

### N (121), by group

Changes collections and release notes; CI, dev tools, AcknowlEDG, docs, tests and expectations; C-generating and
C++-generating back ends (`970f36bb2b`, `2cf6ec6e25`, `a038fb0bd0`, `300f579ce4`, `57059a580f`, `9ab6ee2e9c` (its
`expr.c` change fetches the same node), `97871b1ae8`); IL lowering, which cerastes turns off (`DO_IL_LOWERING=0`:
`e6d962177d`, `69d1f4f22d`, `336beba42f`, `fd29a1a0ff`, `13efbd64de`, `4ddcdbaa70`, `90be2f64da`, `7c2b909425`,
`b7f08788f7`, `6e8f41a708`, `fca07c3e8b`); Microsoft mode, IFC and modules; C++03/C++11-only fixes (`3c88dad4ae`,
`e5cb7da494`); C++26-only warnings (`4692ccbd91`); performance, memory and crash fixes with no change of result
(`d3ac608a9a`, `f5c5ce59ee`, `b99e5427e6`, `5ab4e3931f`, `c84b538e19`); multiple translation units (`17ff22e4f7`);
reproducible builds (`78685b6e44`); `dc73b29aaa` (the pin has the fork's own fix).

## What the pin move changes (Part E, session 3's final rehearsal, 2026-12-24; it replaces the older tables)

cerastes `788cb96544` (M4.7 session 6's last code; its pin `c8a18a5c47`) against the fork's `db189714a1` (after it the fork's `cerastes` got tests, recordings and text only), on the workstation. The tip builds without a patch. **No must-fail test would verify, no verified or `error` test is refused but question 744's, and every difference has a named cause.** Compared: 15,534 Viper entries (15,528 the same, 6 gone: 744), 5,880 rejection runs with their texts, 162 other
rejected and front-end runs, the walker listing of 11,758 files, the walker oracle (none changes), the two readings of every test and example (21,773 runs, as at the pin), the 617 golden and front-end files through `run_tests.py` (1,459 passed; the 8 failures are below). Which run was made at which of three tips, the probes, the totals: `internal/pending/m5b/s3/reports/edg-box-report-2.md`; the lists: `internal/pending/m5b/s3/part-e/`.
**The `expect:` lines of 16 test files and one page example change, on the owner's word only; one is a must-verify that is lost** (`fnptr_typedef_repeated.c`, question 744). M4.7's sessions 7 and 8 come before the pin move: the comparison is made again on their tree.

| Test, page or text | What changes at the tip | Cause | `expect:` line changes? |
|---|---|---|---|
| `tests/scalar/negative/reject_pragma_gcc_diagnostic.c` (c23, c++20) | accepted: its only refusal was #1675 | `d2a3c083a1` | yes (L8, L13) |
| `tests/il/m3/p3d_diag_pragmas.cpp` | the warning at L17 is gone | `d2a3c083a1` | yes |
| `doc/.../pages/verifying.adoc` L1954 (and record 0017 item 2) | `#pragma GCC diagnostic` is no longer refused | `d2a3c083a1` | page text |
| `tests/memory/negative/reject_qualified_pointer_init.c` (L13), `_arg.c` (L18), c23 | EDG's `bad_initializer_type`, `incompatible_param` for `cerastes-unsupported_expression` | `b342742109` | yes |
| `tests/memory/negative/reject_const_laundering_{arg,init}.cpp` | the same errors, now EDG's own (`#167-D` warnings before) | `286277e217` | no |
| `tests/annotations/negative/generic_lambda_pack_in_template_contract.cpp` | `expansion_contains_no_packs` at L12 is gone; three errors stay | `182106dd22` [I: by subject] | yes |
| `tests/annotations/negative/forall_function_template_decltype{,_plain_param,_unused}.cpp`; `doc/.../examples/annotations/errors/forall_decltype_parameter.cpp` | `bad_attribute_template_substitution` for `annotation_substitution_error`, same line | commit R (`ecc39582bd` and after) | yes, four |
| `tests/annotations/negative/lemma_reject_unanchored_hand_assert_{deprecated,extension}.c` (c23, c++20), `_extern_c.cpp` | `spec_only_not_alone` (#3656) for `cerastes-ghost`, same line (5 runs; the listing loses the routine) | `3cc9c9c876` | yes |
| **new** `tests/annotations/negative/lemma_reject_call_in_code_before_lemma.c` (c23, L16), `lemma_reject_call_later_lemma.c` (c23, L18) | `spec_only_redeclares` (#3640, "was declared before") for `cerastes-ghost`, same line; still rejected | `ffe55e1e63` | **yes, two** |
| `tests/memory/fnptr_typedef_repeated.c` (c23, c++20; **verified** at the pin) | #3607 at L12 (`typedef first_fn *FP; typedef int (*FP)(int x);`) | question 744 (`dff5527ddb`, `40683ddb78`, `86a19a1bf5`) | **yes: a must-verify is lost** |
| `tests/memory/negative/fnptr_typedef_repeated_plain_first.c` (`error check @ L18`), `_requires.c` (`error precondition @ L25`) | #3607 at L12 | the same | yes |
| record 0076 L301 "Known limit (question 744)" | the limit is gone; `annotations.adoc` L419 then holds for a pointer typedef too | the same | record |
| `tests/annotations/negative/template_predicate_returns_int.cpp` | the listing gains `eok_bool_cast` in each instance's contract; same diagnostics | `250fb5d9c4` | no |
| raw texts of 38 `ghost_*`/`lemma_*` and related runs; `annotations.adoc` L2032 (#3628), L2068-2070 (#3621, #3620, #3622), L2107 (#3618), L2129 (#3628) | error numbers +22 (to 3650, 3643, 3642, 3644, 3640, 3650) | upstream merge | no; **the page's numbers do** |
| raw texts of `pp_value_wraps` (16 test runs, 2 of `verifying/pp_value_wraps_rejected.c`) | #3634 to #3657 (+23); the driver uses the tag | upstream merge and the tip's messages | no |
| `#pragma GCC ivdep` before a loop (no test) | **accepted** (reaches Silicon), also with annotations between pragma and loop (warning #607); #1675 at the pin. **Unsound without a refusal by name** ("Owed" 1) | `5e001111a4` | a new must-fail test |
| `__remove_pointer(int*)` as statement, first parameter, functional cast, under `sizeof` (no test) | accepted; `__remove_extent(int[n++])` refused as a VLA | `06d634f299` | - |
| subscript of a prvalue array (probes `fd/b4, b5, c2`; no test) | warning #111 gone, `int [2]` to `int [1]`; refused by cerastes at both | `dba3b930f3` | - |
| ghost code in a GNU statement expression in a constant context (probes `m1-item2/*`, `ce/if_constexpr`) | some of them EDG's #28 for `cerastes-ghost`; refused at both | `6843491205` | - |
| the front end's own `noreturn` events (builtins' types; `void _Exit(int);`) | **gone**: no `noreturn` event without an IL entry in any run, so the pin move's attribute rule needs no `noreturn` in its allow-list for them | `1fb8e95a7b` | - |
| flags cerastes does not set yet: `RAF_INCOMPLETE_PLACE_OPERANDS` (745), `RAF_FIRST_DECLARATION` (Q) | nothing changes by itself [I: no test differs] | - | the pin move's own flip (745) |

**The reader of the events** (items 14 and 15 below, as a probe): no verified or `error` test is refused, no Viper changes; 43 rejected runs of 26 files change (21 `pp_*` files gain the event, 5 files with a written attribute). The front end's own `noreturn` raises no event any more. A rule that refuses any event at all would refuse 2,126 runs: libc++ uses `_Pragma` itself.

**Commit Q's flips: none.** With `RAF_FIRST_DECLARATION` on `predicate` and `pure` (an uncommitted patch, `part-e/probe-first-decl.diff`) no Viper file, rejection, text, listing or
golden differs from the tip's. So every test of the flag has to be written by the pin move. EDG's stock build in clang mode accepts a mark between a template's definition and its first
instantiation; cerastes's configuration refuses it (`#1846`, run on the two texts of `GH-first-decl-clang-body-ok` with `cerastes::pure`).

## Owed by the pin move (each item with what would go wrong without it)

**The fork's tip is eligible for the pin only with items 1, 14 and 15** (item 1: the advisor, 2026-12-23; 14 and 15: unsound if the events are taken without what the items say, session 2, with an auditor's read of the fork's fix-ups; judged on cerastes `6444c041`; session 3's rehearsal repeated it on `788cb96544`): every finding of session 1 through which a wrong program could verify is fixed in the fork, or is refused by name in cerastes (run at the pin
and at the tip). **No session pins `7ca74c058a` or a later commit of the fork's `cerastes` before M5b's pin move** (the branches `cerastes-1010*` and `cerastes-1021*` are the pins until then). For its planning: record 0017's net (#161, #1675) loosens whenever upstream teaches
EDG a pragma, twice in this range; a list of *accepted* pragma names, read from the text, would fail closed at later merges.

1. **`#pragma GCC ivdep` is refused by name** (T-U, F-A; **unsound without it**). At today's pin EDG does not know the
   pragma (#1675, which `verify` makes an error); the merged front end accepts it silently, and g++ honours it, so
   the binary can differ from the program verified. The refusal reads the text (`#pragma` and `_Pragma`), not the IL:
   with an annotation between the pragma and its loop EDG only warns (#607) and the IL holds nothing. Must-fail
   tests: the pragma directly before a loop, with a `CERASTES_INVARIANT` between, in both orders (annotation, pragma, loop gives no
   warning at all: Audit M2 item 5), through `_Pragma`, in a macro.
2. **`tests/memory/negative/reject_qualified_pointer_init.c` and `_arg.c`** (T-U, F-B; fail closed): EDG's own error
   comes before cerastes's `unsupported_expression`; their `expect:` lines change only on the owner's word.
3. **Error numbers** of the spec-only messages move by 22 (`annotations.adoc` 2032, 2068 to 2070, 2107, 2129 on `788cb96544`).
4. `#pragma GCC diagnostic` is accepted: `reject_pragma_gcc_diagnostic.c`, `il/m3/p3d_diag_pragmas.cpp`,
   `verifying.adoc` 1857, record 0017 item 2.
5. **The three `decltype` tests and the page example** move from cerastes's `annotation_substitution_error` to EDG's
   `bad attribute argument substitution` at the same line (commit R; the owner's rule of M5b's row).
6. **`RAF_FIRST_DECLARATION` on `predicate` and `pure`** (commit Q): the flag's registration, its must-fail tests, the
   page. Q's flips are measured in cerastes's mode (Part E): EDG's stock
   build defers the scan of a template's body in clang mode and accepts a mark between the definition and the first
   instantiation; cerastes's configuration has no deferral and refuses it (run in Part E). Both are sound (Audit Q's re-read).
7. **The leading contract that later declarators lost** (fork commit `dec7d447a6`): done ahead of the pin move, on the owner's word (question 1010 (c), 2026-12-23): `main`'s
   pin is the old one with this fix (`76cfd06573`), its tests are in the suite and record 0007 is amended.
8. **Type-transforming builtins in new places** (`06d634f299`; Audit M2 item 3): without any template the merged front end
   newly accepts `__remove_pointer(int*) x = 0;` as a statement, as the first parameter, as a functional cast and under
   `sizeof`. Part E: cerastes verifies the four forms at the tip (`int`, as clang reads them); the pin move adds a must-verify and a
   must-fail pair, or refuses the builtins by name. `__remove_extent(int[n++]) x` (evaluated by EDG and g++, not by clang) is refused
   (a variable length array): a must-fail test.
9. **A must-fail test for a gap of commit P that the merge closes** (`6def11fe3b`; Audit M2 item 9): a temporary whose
   destructor forbids constant evaluation, made before the constexpr stack grows, was evaluated.

10. **Audit B's missing tests** (`internal/notes/m5.md` line 11 and its neighbours; the plan's §5).
11. **A pin for a structured binding** (upstream changed them twice, `e88c89dc43`, `3071f65c42`; no cerastes test has one):
    `auto [a, b] = s;` is refused today (`unsupported_expression`, run on 2026-12-23).

12. **A typedef declared again with another contract inside its type** (question 744; `internal/pending/m5b/record-drafts.md` 4): the feature macro's test at the
    registration, the flips of the two `fnptr_*` tests, the page's rule goes.
13. **A contract that names a structure completed later, in C** (question 745; draft 5): the flag on `requires`, `ensures` and `decreases`, the flip of
    `fn_type_contract_owns_incomplete.c`, new tests (never completed; completed in the function's body; two files), the page.

14. **The events' reader** (Parts P and A2; drafts 6 and 8): cerastes asks for the events before the front end runs, refuses an event whose chain holds a macro of `<cerastes.h>`, and refuses a kind it does not know.
    **Unsound without question 1020's comparison** (record 0011 item 4, on `main` with `q1020-main`): an annotation can *prevent* an expansion that another compiler makes (`ID(void F ANN(1) (int x);)` with `#define F(p) _Pragma("pack(1)") F(p)`:
    Audit P+A item 1, `internal/pending/m5b/s2/probes/audit-pa/rev1.c`), and then there is no event. **The audit of this reader also reads the fork's fix-ups `edb71fd4c7..67a4eb8498`** (the chains' shared storage in `macro.c`; no auditor has, the advisor did), and the tip is not eligible for the pin without that. The pin move's plan says whether an own file's `__COUNTER__` and `_Pragma` outside every annotation are accepted from then on.
15. **The attribute events' allow-list** (draft 8). A name is not enough: `alignas` on a type-id (`using T = int * alignas(16);`) is dropped by EDG and applied by g++, on a declaration both apply it. Match each event to an IL attribute entry at its position (equal by construction, `attribute.c`;
    listed over 28,028 runs in cerastes's configuration, 2,605,645 entries, no exception). **The whole position counts, `orig_seq` and `orig_column` too, and the name:** in a macro's argument `seq` and `column` are the invocation's, and on those two a dropped
    `alignas(16)` inside `CERASTES_LEMMA(...)` hides behind `cerastes::requires` (the rehearsal's first patch had this), and refuse one that has none, `[[maybe_unused]]` and its kind aside. The front end's own `noreturn` (`__builtin_trap()`, a program's own declaration of `_Exit`) raised events without an entry; since session 3 it raises none (`1fb8e95a7b`), so no exception is needed: an event of an own file without an entry is an attribute that the program wrote. It closes, all accepted today: an attribute-declaration at file, namespace and class scope (`[[omp::directive(...)]];`), attributes of `using` declarations, `using` directives and
    namespaces, attributes before `static_assert`, `using enum`, `extern "C"`, on a class or enumeration without a declarator, on type-ids and `(void)`; and `sizeof(int __attribute__((mode(__QI__))))`, which is 1 for EDG and gcc and 4 for clang (**wrong for a clang build today**; no test).
16. **The anchor of `CERASTES_LEMMA` becomes a second net** (Part A1; draft 7): must-fail tests with each prefix, in both languages, without the header's anchor.
17. **EDG's own diagnostic pragmas in a system header** (Audit I item 1; unreachable today: no header of the toolchains holds one): `encode.cpp` refuses `#pragma diag_*` in verified files only, but the pragma outlives its header and would silence every diagnostic the driver raises (#161, #1665,
    `pp_value_wraps`). Drop the file filter, or refuse where the pragma is in force at a verified position.
18. **Part I and `--separate_pp_tokens` are in the pin already** (questions 1021, 1027; without the literal check, so record 0011 item 4 (d) stays the only guard for a literal out of range in a condition): the tip's number of `pp_value_wraps` is 3657, today's 3634; the driver uses the tag. The page's error numbers of item 3 move by 22 and one more for the messages after them.

19. **vlibc's new functions move with the pin** (the owner, 2026-12-24, questions 1028 and 1029): vlibc `more-functions` (`3d992b4`) and cerastes `vlibc-more` (`1362c7eb`) land together, never one alone (`test_vlibc_contracts.py` reads the vlibc clone's working tree). What is owed is that branch's
    `internal/notes/vlibc-more.md` §1: twelve lines of `trusted_contracts.txt`; the three existing tests as 1029 says; record 0075 item 14's macOS paragraph; the pages `verifying.adoc` and `annotations.adoc`; `m8.md`; the time of `string_n_src.c` on macOS. The owner pushes vlibc before the cerastes commit that pins it. Contracts on `vlibc_isdigit` and `vlibc_isxdigit` (1030) are a later vlibc session's.

20. **Two tests of a lemma called before its definition, in C** (Part C; `ffe55e1e63`): `lemma_reject_call_in_code_before_lemma.c` (L16), `lemma_reject_call_later_lemma.c` (L18): EDG's `spec_only_redeclares` for `cerastes-ghost`, the same line, still rejected: their `expect:` lines change on the owner's word. cerastes's uniqueness rule (record 0074 item 16 (b)) stays as the second net.
21. **Question 824** (the owner's answer of 2026-12-24, M4.7's): session 7 adds a refusal beside functions without a body that hand over a block; the pin move meets it.
22. **`vlibc_` twins for the library functions that a program may no longer define** (the owner, 2026-12-24, question 839: "We should rename them like memcpy then"; read as: the standard name is refused, and vlibc offers its twin, as `vlibc_memcpy` is `memcpy`'s). `abs`, `labs`, `llabs`: written (item 19). **To be added in vlibc:** `<ctype.h>` (`isalpha` to `isxdigit`, `tolower`, `toupper`), each with a contract under both names (your 1030 has `vlibc_isdigit` and `vlibc_isxdigit` for a later vlibc session already: one session for all of them); vlibc's `CLAUDE.md` says why it has no `<ctype.h>` today: read it first.
    When vlibc declares such a name, cerastes's own list of the names that compilers know (`compiler_may_call` and its table in `src/backend/encode.cpp`, record 0076 item 8) holds it too: the refusal by vlibc's list comes first, one report.
23. **What M4.7's session 7 refuses now** (questions 832 to 836, 838, 839) meets the pin move's own refusals: `#pragma` and attribute events are read twice then (cerastes's recorder and the fork's reader); one report each.

### F-E, a wrong constant at today's pin that the merge fixes (`b85cc47537`)

The pin's evaluator gives 9 for a `constexpr` function whose `switch` enters a `for` loop through a `case` label; the merge, and C++, give 5 (T-U's probe `p15`).
Not reachable: cerastes refuses a `constexpr` function and any call evaluated at compile time (run at the pin and the tip, 2026-12-23). T-U's other probes run through
both builds: `p05` (Viper and walk identical; 3 lines of `--il_display`), `p10` (refused at both; the destructor the pin dropped is in the IL now), `p12` (refused at both, IL identical).

## Open audit findings, with homes

**Closed by session 2's fork commits:** the virtual destructor's override; spec-only code run in a statement expression; the C++ generator's open group; a dependent contract that is not converted to `bool` (the entries below say what each was; the pin move's tests for the statement expression
and "Owed by M5" 1 stay).

- **`--g++` and Microsoft modes only** (cerastes emulates clang, where the call is refused; checked on 2026-12-23): a
  `RAF_NO_CONSTANT_EVALUATION` mark on the first `extern "C"` declaration does not stop the constant evaluation through
  the unmarked definition in a second namespace, or through a second definition that is only warned about. Home: the upstream draft's known limitations; no cerastes consumer.
- **A virtual destructor** whose override, and not the named one, has a `RAF_NO_CONSTANT_EVALUATION` attribute is
  evaluated (Audit M1 item 1; `interpret.c` `process_dtor_work` checks the named destructor only, the call path checks
  the override too; older than the merges). Not reachable: cerastes refuses `pure` and `predicate` on a destructor
  (`annotation_checks.cpp` 3324 to 3345). Home: **a fork commit in
  session 2** (the advisor; the fork's own text says that the override is checked, `attribute-registration.md` 483).
- **Spec-only code in a GNU statement expression is run by constant evaluation** (Audit M1 item 2; the rule that
  refuses ghost code in constexpr functions does not see it; older than the merges). cerastes refuses it by its own
  sweep: four forms run on 2026-12-23 at today's pin, all `rejected cerastes-ghost`, and
  eight more forms (a local class's array bound and bit-field, a default member initializer, a template argument: EDG's own
  error #1166; an enumerator, a `case` label, an array bound through an enumerator, an alias: `cerastes-ghost`). Home: **a
  fork commit in session 2** (the interpreter refuses to run a spec-only statement).
  `tests/annotations/negative/ghost_reject_stmt_expr.c` and `ghost_reject_case_label.c` pin the refusal in both languages (an
  initializer, `sizeof`, an array bound, a `static` initializer, a `case` label); the pin move adds the two forms whose
  constant depends on the ghost write (a `constexpr` local, a `static_assert`).
- **C generation only** (Audit M1 item 3; fail closed): a spec-only local of aggregate type with a non-constant
  initializer is an error when EDG writes C (`lower_c99.c` has no spec-only skip). cerastes lowers nothing. Home: the
  upstream draft's to-do.
- **Two crashes in constant evaluation without any attribute** (Audit M1 item 6; fail closed; not checked on
  unmodified upstream): an explicit virtual destructor call of a union member; `delete` dispatched to the destructor
  of a class template's instance. Home: M8's list of EDG differences.
- **A copy done by a constructor template is taken as a trivial copy** (Audit M2 item 2; upstream's; older than the
  merge): with `B(const B&) requires false = default; template<class U> constexpr B(U&&) : v(7) {}` and `struct D :
  B<int> {}`, `D e = d;` copies bitwise in EDG (value 1; clang and g++ give 7), `__is_trivially_copyable(D)` is wrong, and
  a `RAF_NO_CONSTANT_EVALUATION` attribute of the constructor is never asked. Not reachable: cerastes refuses class
  template instances and structs with a base. **Unsound if M5 or M7 accepts such a class.** Home: session 2's Part U
  (reproduce on unmodified upstream, then `internal/edg_bugs/`) and M5's list.
- **An internal error** for a contract behind old-style parameter declarations, `int f(x) int x; [[...]] { ... }`
  (Audit M2 item 4; fail closed; older than the merge). Home: the upstream draft's to-do.
- **The C++ generator leaves a `[[...]]` group open** that ends in a registered attribute (`cp_gen_be.c` 7809, since
  `ae98d79a22`; run T): only code written by `cpfe-cp` is broken; cerastes does not build it. `GH-first-decl-ok` and
  `GH-first-decl-clang-ok` case 4 are recorded as failures for it. Home: **a fork commit in session 2**, which removes the two
  lines of `edg_x86_64_cp/changes.log` and the four `edg_x86_64_cp.4.*` files; its test covers a registered attribute last in a
  mixed group, and a `using` prefix with only registered attributes on a first declaration and on a redeclaration.
- **Upstream's new configuration `edg_variants_cp`** (never run by us) inherits `edg_x86_64_cp`'s recordings but keeps the old
  macros, so `GH-generic-lambda-substitution` 1, 2, 4, 6 and 8 fail there (session 3's measure of the 32-bit pair and of upstream's four new pairs: `internal/pending/m5b/upstream-sections.md`, the to-do; one rule of the fork did not fire in the 32-bit build and is fixed, `268d528b50`; no other refusal is missing).
- **For probes on a stock `cpfe` in clang or GNU mode:** an uninstantiated function template is not scanned there; use
  `--no_defer_parse_function_templates --instantiate=used`, else "no diagnostic" proves nothing (Audit M2 item 1).
- **A contract of a template that depends on a parameter is not converted to `bool`** in the instance (lane R; older
  than M5b): `requires(x)` with `T = double` leaves a `double`, with a class that has `explicit operator bool` the class.
  Not reachable: cerastes verifies no template. Home: a fork commit in session 2 (convert; a failed conversion is the
  substitution error), and the M5 list below whatever the fork does.
- **A concept whose definition holds a lambda that names a parameter of its requires-expression** is folded wrongly, also
  without any attribute (Audit R's re-read, item 2): `template<class U> concept KL = requires(U a) { requires [] { return
  sizeof(decltype(a)) > 0; }(); };`, `static_assert(KL<int>)` fails in EDG, gcc and clang accept it. A contract that names it
  says `false`. Not reachable: cerastes refuses the concept (a template) and every concept-id (`enk_concept_id`): nine programs
  run on 2026-12-23 (the concept in the file or in an included header; a contract, a body, an enumerator, an array bound, a
  `case` label, a type under `sizeof`) and a system concept. **The tip is eligible for the pin on these two named refusals; the
  pin move adds the forms as tests.** Home of the wrong fold: session 2's Part U.
- **Microsoft mode only:** `enum E9;` in a lambda of a contract of a template is accepted and `sizeof` of it stays dependent in
  the instance (Audit R's second read). In cerastes's mode the form is an error. Home: the upstream draft's known limitations.
- **Smaller notes, each with its home.** M5's users meet them, all fail closed: a contract's lambda with `-> T` or `sizeof...` is refused in a template; an error that
  only the instance has is printed twice (Audit R 8, its re-read 5); the type `T (*)[N]` with N = 0 in such a lambda is accepted since R1, as clang and g++ do (Audit R 7: M5's list). M8's list of
  EDG differences: `__attribute__((alias("lem")))` names a lemma in a string (a native build fails to link); the pragmas EDG knows and says nothing about (`STDC FP_CONTRACT`, `FENV_ACCESS`,
  `GCC target`, `push_options`, `pack`, `weak`, `redefine_extname`), the same at the pin (Audit M2 6). Session 2, to read: the function-template twin of `decl_routine` for a mismatch that only warns
  (Audit Q's re-read 7; lane Q read it and found none), an assertion that EDG never matches a registered name itself (note 4); `declarator.h` 216 to 226, a macro between another and its comment (Audit M1 7).
  A user's own `__builtin_abs` with another type (Audit Q F1): the fork refuses the flag there; cerastes refuses the call of the builtin, not run without one.
- **EDG keeps two templates** for `constexpr int f(auto)` and `template<class T> constexpr int f(T)` (Audit Q F3): a mark
  on the second is accepted after an evaluation of the first; every later call is ambiguous. Home: M8's list.

- **Beside question 744's check** (Audit 744, 2026-12-23; `internal/pending/m5b/s1b/auditor-report-744.md`): a C23 redefinition of a tag whose member differs in a contract is silent in EDG, which keeps the first
  definition; cerastes refuses the second one (M8 opens it: with a check of its own). Two dependent template-name types (`TT<F *>`, `TT<int (*)(int)>`) are not compared. An alias template of `W<U, F *>`
  declared twice alike is refused (fail closed). Home of both: M5.
- **`cerastes::owns(*(D *)bp)` with `D` incomplete** (Audit 745 item 1; older than M5b): the cast is a plain reinterpretation before `D` is completed and an adjusting one after it, where `D` has several bases. cerastes refuses a
  structure with a base today. Home: the row that opens base classes.
- **An EDG internal error** (Audit 1010 note 7; fail closed; not drafted): `void aa(), bb(auto x);` and a call of `bb`.
- **To be settled by reading records 0047 item 5 and 0052 item 4** (Audit 1010 note 5; it lets the caller know less, not more): a function with `owning` and `ref_to_uninit` and no written `ensures` is accepted.

- **Session 2's audits** (`internal/pending/m5b/s2/audits/`; none blocking). Fork, for the upstream draft's to-do: three positions of Microsoft mode raise no attribute event; `__builtin_has_attribute` raises one for a query; a precompiled header with events was tried by hand only; modules not at all. M5:
  the conversion of a contract to `bool` counts the expression arguments, right for every signature registered today, unproved for one that mixes kinds (Audit I item 10).

## What the fork's events carry (Parts P and A2)

**The whole chain of macro invocations,** outermost first, in every configuration: name, position, position of the definition (none for `-D` and predefined macros). Its rule: every invocation whose expansion can have contributed, removed or enabled the event's token, or a token of the text that led to it, is in it; it
can hold more. **Not from the IL's macro invocation records:** they give `__COUNTER__` in `#define W(x) ANN(__COUNTER__ >= 0)` the parent `W`, without `ANN`; their *roots* were right wherever looked at (`macro_channel.cpp` uses the roots). The auditor's fuzzer, about 110,000 events: no missing invocation; lane P's own found the one known limit, once in 1,500 programs: a macro that separates a function-like name from its `(` decides whether an event happens and is in no chain (the prevented invocation again: question 1020's comparison).
An attribute's event carries its syntax, namespace and name as written (in C an alignment specifier is `_Alignas` for both spellings) and its position, no chain. An event too many is possible (a text scanned twice), one too few is not known in the modes cerastes uses (three positions of Microsoft mode raise none). The interface, the tables and what the events do not show:
`internal/pending/m5b/upstream-sections.md` "Session 2", `internal/pending/m5b/s2/tables/`.

## For M8's list of EDG differences (sessions 2 and 3; not chased)

- Two crashes in constant evaluation, stock code, fail closed: an explicit virtual destructor call on a union member, also through a base reference (a loop instead of a crash with `delete` after it); a C `case` label with `sizeof` of a variable-length array.
- `#if 1 ?: 2` is accepted by EDG and refused by gcc and clang; `__has_warning("-Wall")` is 0 for EDG, 1 for clang. With unsigned plain `char` (no target of ours), gcc and clang make character constants in a condition unsigned, EDG `int`.
- Internal errors, fail closed (session 3): in the fork, a statement expression with a declaration in a contract of a function that is defined there (`decls.c` 3730, `find_linked_symbol`; not minimised); without ghost code, `__builtin_addressof` of a set of overloaded functions, and a requires-expression in a function template in Sun and Microsoft modes (`exprutil.c`, "missing default rescan info"; upstream's own).
- An attribute on an elaborated type specifier before the definition, `struct __attribute__((packed)) Y *p; struct Y { char c; int v; };`: EDG applies it to `Y` (size 5), clang and gcc do not (8). cerastes refuses the attribute (38 programs). A candidate for a bug draft, not written.
- **EDG bugs drafted for the owner to file:** `0032`, `0033` and `0034` (session 3; 0032: the text of a macro record that ends in `__VA_OPT__(...)` loses its last `)`: cerastes reads that text, and nothing hides behind the loss; 0033 binds M5, 0034 M7); `internal/edg_bugs/0025` to `0031` (each reproduced on unmodified upstream `6c9d69db9f`; `0023` and `0024` again). 0027 made question 1021; 0028 to 0031 bind M5 ("Owed by M5" 2 to 4). **A candidate not drafted:** the front end's preprocessed output joins two tokens of an expansion when one of the two characters is outside ASCII or a universal character name (`#define ID(x) x`, `ID(sizeof)ID(é)` prints `sizeofé`): seen in the fork, whose option `--separate_pp_tokens` avoids it; not run on unmodified upstream.

## Owed by M5, from M5b's audits (contracts of templates; each unsound if left out)

1. A contract whose type is not `bool` is refused in the encoder, whatever the fork does.
2. A lambda in a contract of a template is accepted only when the fork's rescan is right for it (the precondition in
   `internal/pending/m5b/record-drafts.md` 3).
3. The refusal of concept-ids and requires-expressions in contracts and code stays until the two wrong evaluations
   (a requires-expression in a rescanned lambda; a concept with a lambda) are fixed in EDG.
4. A class with a constructor template that can copy it, or a base of such a class, is not verified before the trivial
   copy bug is fixed (Audit M2 item 2).
5. **A class template's arguments that differ only in a contract** (found by question 744's lane, 2026-12-23): `S<F *>` and `S<int (*)(int)>`, where `F` is a typedef with a contract, are
   one specialization, and its members carry the type of whichever was written first, without a diagnostic: with the plain one first `d.q` of `S<F *> d;` has no contract, the other way round a plain pointer has one. cerastes refuses every class template
   today (`unsupported_declaration`, run on `main`'s and `m4.7`'s builds). M5 refuses a function type with a contract inside a template argument, or gets a fork rule for it.
6. **An instantiation that a contract or ghost code makes first is kept, and real code uses it** (session 3's audits; silent, and no rule about names can see it): `template<class T> constexpr bool isc = requires { sizeof(T); };`, a contract with `!isc<Y>` before `Y` is complete, and `isc<Y>` is false for the rest of the file (true for every compiler without the contract). The same with trait classes, concepts, `std::is_convertible_v<D *, B *>` before the
   classes are complete, a library concept (`std::ranges::range<Y>`) before `begin(Y)` is declared, partial specializations, friend definitions. **No wrong program is known to verify today** (42 programs at the pin `c8a18a5c47`, 2026-12-24, `internal/pending/m5b/s3/probes/inst*`): what stands in the way is the refusal of templates in the program's files, of a library's global and of a concept-id in code, and record 0024 item 6 (a type with a computed template argument). M5 and M7 lift
   these. **A list of forms is not known to close the class:** each of session 3's three audit rounds found another way in which ghost code reaches real code. **The candidate, not measured:** the front end run a second time over the program without its annotations, and the real code compared, as question 1020 does with the tokens (record 0011 item 4: that reading exists already). Its limits (the advisor, 2026-12-24): it shows only differences between the two programs as EDG reads both, not EDG against clang
   or gcc (bug 0034); the two ILs differ lawfully (instances that contracts make, positions, order), so a canonical form of what real code reaches is the real work; an error in the second run must be a refusal. Weigh it against comparing the VIR of the two runs with the contracts left out, which is what the encoder reads. For M5.0's planning, before it lifts one of these refusals or those of record 0074 item 16.
7. **A requires-expression evaluated for an instance sees functions declared after the template** (EDG bug 0033, upstream's; clang and g++ do not): a concept or a requires-expression can have the wrong value. Refused today with every concept and template.
8. **The other ways that Part O does not see** (`internal/pending/m5b/record-drafts.md` 13, "What still differs silently"): owed before a lemma may stand in a namespace, share its name, or stand beside templates (record 0074 item 16).
