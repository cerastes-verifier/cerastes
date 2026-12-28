# Neighbours of the `cxx-library` session (read 2026-12-26, 18:52 to 19:00 New York)

`<wt>` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees`. Line numbers for `m5b` are from its live working tree and can still move.

## What matters most for your plan

- **Commit 3 is not committed.** `m5b`'s tip is still `5408be799f` (18:59). Its final sweep, self-tests and re-read R7 were running at 18:58.
- **"Keep what was written" has no plan yet.** Its worktree is clean at `5408be799f`; a claude process runs there. Everything known about it is in `m5b`'s uncommitted documents.
- **Keep-written does not take item 6 back.** Every text gives the library-class size refusal to `cxx-library`.
- **The two sessions meet at one function.** `reject_library_size` is called from inside `bound_form`, which belongs to the closed list of array bounds that keep-written is meant to open again.
- **No M5 to M7 document names a session that "verifies a program over a library class".** The condition stands only in `plan.md` line 217, `side-sessions.md` and your prompt.
- **I found no text in the repository that puts `cxx-library` after keep-written.** `plan.md` calls keep-written "Next" and lists `cxx-library` under "Any time, blocking nothing".

## 1. "Keep what was written" (worktree `m5b-keep-written`)

**State**
- `git status` is empty, and there is no plan, pending folder or note of its own. I also found no draft in `/home/matt/.claude/plans/`.
- Its copy of `internal/notes/side-sessions.md` lacks the section "An EDG fork session". That text is only in `<wt>/m5b/internal/notes/side-sessions.md` lines 156 to 167, uncommitted.
- **Numbers:** questions from 2000, record **0084**. 0082 was assigned first, but it belongs to M4.5e3. Source: `<wt>/m5b/build/m5b/p1/orchestrator-state.md`, 23:52Z and 23:58Z.
- Missing, because there is no plan: plan size, commit order, full-check plan, function list, whether it bootstraps again.

**Scope as filed (side-sessions.md, items 1 to 5)**
- **Fork half (1, 2, 4):** the front end keeps every bound and constant as written. It is prepared for upstream as bug `0035` ("**The owner files it**"). Item 4 covers `__builtin_memcmp`, `__builtin_strcmp` and their kin, folded as the compilers fold them.
- **cerastes half (3):** "the pin, the readers, the refusals taken back". For mode queries: "The closed list of record 0020 goes when the queries are read this way."
- **Also owed (5):** a pragma operator's event gets the macros and positions of its operand; front-end crashes with `noreturn`.
- **Open design point:** "the expression always, or a mark on the constant that says 'written as a literal'".

**Ordering text**
- side-sessions.md: "The fork half … edits only a worktree of the fork and may run beside any session; the cerastes half … changes `encode.cpp` where S15 and the pin move worked and starts from the `main` that the joint check of 2026-12-26/27 passed."
- `plan.md` line 215: "The fork half may run beside live sessions, the cerastes half after the joint check".

**Which refusals it takes back: the texts disagree**
- Record 0020, amendment item 7: "then items **2 to 5** are opened again".
- `plan.md` line 215: "accepts again what **1607 to 1611 and 1614** refuse". That includes 1607, which is item 1 (run-time bounds).
- `<wt>/m5b/internal/notes/m6-m7.md` says of 1607 "No consumer: it is no standard C++", and `plan.md`'s M7 is the home of lambdas (item 2).

## 2. M5b's pin move (worktree `m5b`)

### Commit 3: files
- **Backend:** `src/backend/encode.cpp`, `annotation_checks.{cpp,h}`, `verify_config.h`.
- **Driver:** `src/driver/two_readings.{cpp,h}`, `verify_main.cpp`, `selftest.cpp`.
- **Scripts:** `scripts/test_run_tests.py` and the new fixture `scripts/testdata/system_fixture/include/sysfix_mode_query.h`.
- **Documents:** `verifying.adoc` (new bullets at about 2014 to 2030), records 0011, 0020 and 0024, `questions.md`, `plan.md`, notes. About 100 new tests.
- **Not touched by Commit 3:** `bootstrap.sh`, `check.sh`, `ci-linux.sh`, `run_tests.py`, `config_macros.cpp`, `tool_paths.h.in`, `src/driver/CMakeLists.txt`. Commit 1 (`9e83b3fe0d`) did touch `src/driver/CMakeLists.txt`.

### (a) The library-class size refusal (record 0020 amendment, item 6)
Category `unsupported_expression`. The text is "the size (or: the alignment) of a class of the library (`X`): it depends on the C++ library that your build links".

`encode.cpp` 18593 to 18657:
```cpp
    // The class, structure or union of the C++ library (declared in namespace `std` or inside it) that `t` is, is a reference to,
    // is an array of, or holds as a member or a base; null when none.  Its size and alignment are those of the library that the
    // front end reads (libc++), while a build may link another.
    static a_type_ptr library_class_in(a_type_ptr t, int depth = 0)
    {
        t = t != nullptr ? skip_typerefs(t) : nullptr;
        if (t == nullptr || depth > 32) { return nullptr; }
        if (t->kind == tk_pointer && t->variant.pointer.is_reference)
            { return library_class_in(t->variant.pointer.type, depth + 1); }
        if (t->kind == tk_array) { return library_class_in(t->variant.array.element_type, depth + 1); }
        if (t->kind != tk_class && t->kind != tk_struct && t->kind != tk_union) { return nullptr; }
        if (in_std_namespace(t->source_corresp.parent_scope)) { return t; }
        for (a_field_ptr f {t->variant.class_struct_union.field_list}; f != nullptr; f = f->next)
        {
            // a member that is a reference has the size of a pointer
            a_type_ptr ft {f->type != nullptr ? skip_typerefs(f->type) : nullptr};
            if (ft != nullptr && ft->kind == tk_pointer) { continue; }
            if (a_type_ptr x {library_class_in(ft, depth + 1)}) { return x; }
        }
        const a_class_type_supplement_ptr extra {t->variant.class_struct_union.extra_info};
        for (a_base_class_ptr b {extra != nullptr ? extra->base_classes : nullptr}; b != nullptr; b = b->next)
        {
            if (a_type_ptr x {library_class_in(b->type, depth + 1)}) { return x; }
        }
        return nullptr;
    }

    // `sizeof` or `alignof` of a class of the C++ library, at a place in a verified file.
    bool reject_library_size(an_expr_node_ptr node, const a_source_position& at)
    {
        const auto& si {node->variant.sizeof_info};
        a_type_ptr t {si.is_type ? si.variant.type : (si.variant.expr != nullptr ? si.variant.expr->type : nullptr)};
        a_type_ptr x {at.seq != 0U && !in_verified_file(at) ? nullptr : library_class_in(t)};
        if (x == nullptr) { return false; }
        reject(Diag::unsupported_expression, at,
               std::string(node->kind == enk_alignof ? "the alignment" : "the size") + " of a class of the library (`" +
                   render_name(&x->source_corresp, iek_type) +
                   "`): it depends on the C++ library that your build links");
        return true;
    }
```
(Brace layout condensed; tokens unchanged.)

- **Two call sites:**
  - 18664, in `reject_computed_sizeof_operand` (18660). That function is called from `constant_value` (18426) and `encode_named_enumerator` (23647).
  - 23152, in `bound_form`, which `reject_bounds` uses.
- **Helper:** `in_std_namespace` (36854).
- **Tests that pin it:**
  - `<wt>/m5b/tests/scalar/negative/reject_library_class_sizeof_wrong.cpp` (rejected at L15, L24, L34).
  - `tests/scalar/constant_written_library_header.cpp` and `tests/scalar/constant_written_sizeof_tm.c` pin what stays accepted.
- **Older neighbour:** `tests/scalar/negative/reject_sizeof_std_array.cpp` (`unsupported_type` @ L9, from M4.4b2).

### (b) Constants as written
- **Definitions:** `integer_text` 51219, `decimal_value` 51225 (no longer static), `constant_as_written` 51247, `FrontEndsOwn` 51262, `AtCaseLabel` 51280, `kept_constant` 51301, `note_constant_not_kept` 51311, `Encoder::collect_constants_not_kept` 53632 (called in `verify_encode`, 53704).
- **`kept_constant` is called in:** `constant_value` 18300, `static_assertion_condition` 19011, `address_constant` 20185, `read_struct_global_init` 21127, `read_array_element` 21417, `encode_named_enumerator` 23607, `fn_initial_constant` 43410, `switch_statement` 48445, `decimal_value` 51227.
- **`constant_as_written` is used directly in:** `lone_zero_chain` 5146, `bound_constant` 23129, `fn_source` 30981, `heap_is_null` 37464, `constant_int128` 49711.
- **`init_element_value`** (45198) only marks its reads as the front end's own.
- `side_effect_not_evaluated` (18411) is older and unchanged.

### Other new functions in Commit 3
- **`encode.cpp`, bounds and lambdas:** `note_vla_bounds` 22964, `reject_vla_bounds` 22986, `reject_unread_lambdas` 23006, `bound_named_variable` 23049, `bound_constexpr_array` 23081, `bound_constant` 23114, `bound_form` 23135, `named_types` 23259, `reject_bounds` 23287.
- **`two_readings.cpp`:** `SystemFiles` 679, `is_mode_query` 702, `statement_expression_at` 752, `evaluation_mode_findings` 844, `TwoReadings::check_evaluation_modes` 1467.
- **`verify_main.cpp`, `verify_command`:** two new gates at 884 to 905.
- **`annotation_checks.cpp`:** `note_type_transform_builtins`, `report_type_transform_builtins`, `is_annotation_lambda`, `is_annotation_routine`.
- **A libc++ name in code:** `is_mode_query` lists `__is_valid_range`, which record 0020 calls libc++'s. It is judged only in verified files.

### What remains after Commit 3
- **Commit 4 (vlibc), same day, prepared in `<wt>/m5b/build/m5b/p1/c4-wt`:**
  - merge of `vlibc-more`, the pin `third_party/vlibc` = `3d992b4`, record 0075, pages, `tests/vlibc`;
  - `scripts/vlibc_contracts.py` and `scripts/test_vlibc_contracts.py`; three tests that defined `abs` (question 1613).
- **One joint full check, run by S15's session on clang4.** S15's state file: "ORDER: Commit 4, the lint commit, merge m5b (its Commits 2, 3, 4), merge main, quick comparisons, the joint check, the closes, fast-forward of main." `main` moves once, by S15.
- **S15 adds a reader too:** its `static_const_scalar_local` calls `kept_constant` at that merge.
- **`main` is ahead of your base.** It stands at `c29229d6fd`: four planning commits for MA, documents only, not in `m5b` or `cxx-library`.

### Notes sections
- **`internal/notes/m8.md`, "From M5b's pin move" (1016):**
  - a file rewritten during a run; the operand gap of pragma events; a system header that ends in a pragma;
  - for M5: three `noreturn` events at one position for a template instantiated twice.
- **`internal/notes/m5b.md`, "Owed by the pin move" (181):** 23 items. None concerns the choice of C++ library.

## 3. M5, M6, M7

**Branches and plans**
- Branches: only `m5b` and `m5b-keep-written`, both at `5408be799f` "M5b's pin move, Commit 2 …".
- Worktrees: those two; `m5b-lane` (detached, `6be6ba957d`); `c4-wt` and `t-wt` below `m5b/build`; and `m5b-fork`, the EDG fork's.

| Plan in `.claude/plans/` | Status | Source it names |
|---|---|---|
| `m5-0-mutate-typed-locals.md` | done 2026-12-23 | `scripts/mutate.py`; no library headers |
| `m5b-edg-fork.md` | fork half done 2026-12-24 | `annotation_checks.cpp`, `register_attributes.cpp`; system headers only as a route for pragma events |
| `m5b-pin-move.md` (31.5 KB) | Commits 1 and 2 landed | system files in §2 G4, G5 and V2; must-verify "a libc++ header whose own macros run `_Pragma`" |

There is no plan for M5.0, M5a or M5c to M5g.

**`<wt>/m5b/plan.md`, verbatim.** `main`'s text for these sections is the same but for the M7 lambda line.

> **Before M5: M5.0 Type traits** (302). "M4.4b2 skips a static assertion whose condition calls a function (a `constexpr` one included), uses a type trait (`std::is_integral_v<T>`, `__is_integral(T)`, `std::is_same_v`), names `std::numeric_limits<T>` or another entity of a system header … This session decides how such conditions are encoded or checked, so that M5's integral `T` and M6's requirement contracts rest on a known reading of type traits. One session, after M4.8 and before M5a; its scope is planned at its own planning"

> **M5** (317). "**Goal:** parity with the VeriFast PRs. A template is verified once, and the result is used at every eligible call site." … "The critical path is M5a → M5c → M5d → M5e → M5f → M5g."
> - M5a Eligibility: "the fail-closed checker on prototype IL; a verdict per template … verification results unchanged"
> - M5b EDG (box): "**the fork half is done** … **Left: the pin move** (M4's row 11), with vlibc's `more-functions`"
> - M5c: "a generic Viper method per eligible template, verified even when never instantiated; an opaque `T` as an empty Viper domain"
> - M5d: "the limits as ghost formal arguments with VeriFast's linear constraints as `requires` (no axiom, no assume)"
> - M5e: "callers call each instance's method; one Silicon run holds the generic method and the instances"
> - M5f: "explicit specializations, the call graph keyed by instance, templates in user headers"
> - M5g: "the ports with line maps, VeriFast on originals and mutants, `internal/differential.md`"

> **Gate G2** (355). "**Deferred to M7**: `generic_body`'s `assign` and `same_ref` (references) and all of `function_template_general_contract` (constructors and destructors)"

> **M6** (359). "contracts attach to concept requirements; a generic body is verified once against those contracts only; each instantiation discharges an obligation that the overload actually selected satisfies the requirement's contract."

> **M7** (395). "References encoded as pointers. `new`/`delete` (and `new[]`/`delete[]`). Classes: data members as M4.5c's struct cells, member functions, `this`, constructors and destructors with contracts … Lambdas in code, and compile-time code (`if consteval`, `consteval`, `constexpr`) by its compiled result"

I cut the M5 task list, the M6 encoding and tests, and the docs and acceptance items. They are at lines 319 to 338, 363 to 391 and 407 to 414.

**What they say about the C++ library**
- **M5.0** (`m5.md`): conditions that "name an entity of a system header (`std::numeric_limits`)". The first planned contact with library entities.
- **M5a:** "`std::integral` identified by entity (concept template `integral` in namespace `std`, **through inline namespaces**)"; it must also recognize `vstd::integral`.
- **M5f:** "**system templates only through contracts**"; "specializations of system templates stay rejected".
- **"Owed by M5"** (`m5b.md`):
  - 3: concept-ids and requires-expressions stay refused until two EDG bugs are fixed.
  - 4: no class with a constructor template that can copy it.
  - 6: names a library concept, `std::ranges::range<Y>`.
- **Containers:** no M5 to M7 text plans to verify `std::string`, `std::vector` or another container. `references.md` 345 says library models (`std::optional`, `std::variant`, `std::shared_ptr`) are what "no milestone lists yet".

**vlibc's C++ counterpart: `/home/matt/Documents/cerastes/vlibcpp`** (`2fb53b1`)
- It is header-only: `vstd::array`, concepts, type traits. "`cerastes verify` does not support templates", so its contracts are only type-checked.
- Its `CLAUDE.md` line 39 leans on today's choice: "`clang++-21` with `-stdlib=libc++` (cerastes's Linux front end reads libc++ 21)".
- Line 25: its design "has no cerastes decision yet".

## 4. Questions 1037, 1038, 1601 to 1606

- **1037:** closed list of accepted pragmas; every other pragma in a verified file is refused. The owner: (a).
- **1038:** `__COUNTER__` and `_Pragma` in own files stay refused; the events are a second net. The owner: (a).
- **1601:** live pragmas are found by a text scan, exempting lines that the front end's listing marks as skipped in both readings. The owner: "B".
- **1602:** `mark` is off the list.
- **1603:** the 16 type-transforming builtins are refused as identifiers in verified C++ files. "A".
- **1604:** a second `expect:` line is removed from two files. "A".
- **1605:** `T{{4, 5}}.a[i]` and `sizeof(T{{4, 5}}.a)` stay accepted. "A".
- **1606:** `#pragma GCC system_header` is on the list (settled without the owner, for his review).

None of the eight names a libc++ macro or header. Texts beside them that do:
- **Record 0074 item 18:** libc++'s `_Pragma(_LIBCPP_TOSTRING(...))`; "libc++'s own headers run `_Pragma` (2,126 runs of the corpus)".
- **Table T-E** ("No header of the corpus has one"): made while reading libc++.
- **`annotation_checks.cpp` 1983** (comment): `_PSTL_PRAGMA`, `_LIBCPP_PUSH_MACROS`.
- **`config_macros.cpp`** 70 to 72, 102, 271, 277: the library-identity macros and the text "cerastes reads libc++, and a build may read libstdc++".

## 5. Who touches what

"Filed scope" means the notes imply it; no keep-written plan confirms it. "None named" means no M5 document names the file or function.

| File / function | Keep-written | Pin move, Commits 3 and 4 | M5 planned | cxx-library |
|---|---|---|---|---|
| `encode.cpp` `library_class_in`, `reject_library_size` | no (item 6 is not its) | 3: new | none named | yes, removes or conditions |
| `encode.cpp` `reject_computed_sizeof_operand` | none named | 3: first call site | none named | yes |
| `encode.cpp` `bound_form`, `bound_constant`, `reject_bounds`, `named_types` | filed scope (item 3 of 0020) | 3: new; second call site | none named | **shared**, through 23152 |
| `encode.cpp` `kept_constant`, `constant_as_written` and their readers | filed scope ("the readers") | 3: new | none named | only if constants from the library are opened |
| `encode.cpp` `init_element_value`, `static_assertion_condition` | filed scope (readers) | 3 | M5.0: static assertions | none named |
| `encode.cpp` `reject_unread_lambdas`, `reject_vla_bounds` | unclear (texts disagree) | 3: new | M7: lambdas | no |
| `encode.cpp` `declaration_level_checks`, `Encoder::run`, `callee_for_call` | none named | 3: `Encoder::run` | M5: template refusals (`m5.md`) | none named |
| `annotation_checks.cpp` | none named | 3: type builtins | M5.0: home of the 16 builtins | comment at 1983 |
| `two_readings.cpp` `is_mode_query`, `evaluation_mode_findings` | filed scope (item 4 of 0020) | 3: new | M7: compile-time code | `__is_valid_range` |
| `verify_main.cpp` `verify_command` | filed scope, if gates go | 3: two gates | M5e: notes after the verdict | yes: options, success line |
| `verify_main.cpp` `build_edg_command` | none named | no | none named | yes |
| `tool_paths.h.in`, `src/driver/CMakeLists.txt` | none named | no | none named | yes |
| `config_macros.cpp` | none named | no | none named | yes |
| `scripts/bootstrap.sh` | none named (the pin changes) | no | none named | yes |
| `run_tests.py`, `check.sh`, `ci-linux.sh` | none named | no | M5a, M5e: header forms | yes |
| `third_party/edg`, record 0001 | yes, a new pin | no (Commit 1 did) | M5g: only if G2 needs a merge | 0001 |
| `verifying.adoc` | filed scope (bullets at about 2014 to 2030) | 3 and 4 | own pages | yes: 1589, 1641, 1671, 2018, 2019 |
| Record 0020, amendment | items 2 to 5 (item 1: texts disagree) | 3: writes it | M7 | item 6 |
