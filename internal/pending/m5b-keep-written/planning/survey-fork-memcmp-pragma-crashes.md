**Surprises**

1. **Only the `void*` path of `memcmp` returns byte differences.** `strcmp`, `strncmp`, `wcscmp`, `wcsncmp`, `wmemcmp` and `u8memcmp` already return -1/0/1. The `memcmp` value is whatever the *host's* `memcmp` returns [R `interpret.c:13024`].
2. **The fork's own tests already record the defect.** `constexpr-string.sft.cpp` expects `== 1` and its recordings show `131 == 1`, `128 == 1`, `±255` (`.constexpr-string.rto/default.*.txt`).
3. **`__builtin_bcmp` is not constant-evaluated at all** (no `case` in `interpret.c`), although gcc folds it.
4. **An existing pp-event test already records Part 2's gap.** `GH-pp-events-chain.sft.cpp` has `_Pragma(STR(push_macro("N")))`, and its expected line is `_Pragma at line 37 column 1 in []`.
5. **All four `noreturn` / `using enum` crash sites are upstream code** by blame. None is series code.

`F` below is `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork`, `W` is `.../worktrees/m5b`.

## Part 1: comparison builtins

All evaluation is in `do_constexpr_builtin_strcmp` (`F/src/interpret.c:12804-13046`, dispatch `14768-14822`). `folding.c` folds none of them [R by grep].

| Builtin | Where | Value today | Change |
|---|---|---|---|
| `memcmp` (`void*`) | 12942-13044 | host `memcmp` difference | at 13024, reduce to `(r > 0) - (r < 0)` [R] |
| `wmemcmp`, `u8memcmp` | element loop, 12995 | -1/0/1 (`cmp_integer_values`, `const_ints.c:289-333`) | none |
| `strcmp`, `strncmp`, `wcscmp`, `wcsncmp` | same loop | -1/0/1 | none |
| `bcmp`, `memcmp_eq`, `strcmp_eq`, `strncmp_eq`, `strcasecmp`, `strncasecmp` | not evaluated | not a constant | none for ordering; `bcmp` would be a new feature (only zero/non-zero matters) |

- **No `char_traits` route in the front end** [R]. libstdc++ 16 uses its own loop returning ±1 during constant evaluation (`char_traits.h:376-386`), so the `compare` problem is libc++'s path [I].
- **gcc shortcut:** in `gpp_mode`, the same pointer twice gives 0 (12927-12932) [R].
- **To measure:** the loop compares elements unsigned. For signed `wchar_t` with the high bit set I would expect the wrong sign, yet the tests at `constexpr-string.sft.cpp:320,337` record no failure. Do not claim either way without a run [I].

**Other candidates where the front end may differ from gcc or clang** (all [I], unmeasured):
- `__builtin_clz(0)` / `ctz(0)`: the loop at `interpret.c:12369-12390` just counts to the width.
- `__builtin_constant_p` (`interpret.c:14360`, `folding.c:11107`).
- `__builtin_object_size`.
- Pointer relational or equality comparisons of unrelated objects or literals.
- Floating contraction and excess precision.
- `nan` payloads.

**Tests whose recordings change:** `tests/imported/clang/cpp/SemaCXX/constexpr-string.sft.cpp` (`default.1` to `default.7` show the values; check the `edg_x86_32*` overrides). The other hits are unaffected: `changes/EDGcpfe24966` (`< 0`), `EDGcpfe22561` (`== 0`), `gh-397-null`.

## Part 2: the pragma operator's event

- **Structure** `a_preprocessing_event` (`F/src/macro.h:159-186`): `next`, `kind`, `position` (of the operator only), `n_invocations`, `invocations[]` (name, position, definition position; outermost first), and attribute fields. Events live in file-scope IL memory and are not IL entries, so adding fields changes no IL layout [R/I].
- **Recording:** `macro.c:6924-6929` (`_Pragma`) and `6949-6953` (`__pragma`) call `record_operation_event` and then `collect_event_chain` (1609-1697) *before* `scan_pragma_operator` (3353) [R].
- **Why the operand is missing:** `(`, the string and `)` are fetched inside `scan_pragma_operator` with macro expansion on. Their invocation nodes do not exist yet when the chain is computed, and their positions are never stored [R].
- **Smallest change** [I]:
  - Keep the record where it is, for ordering, but have `record_operation_event` return the event.
  - Note `pp_invocations_count` before the scan.
  - After the scan, compute the chain, also marking every node created during it.
  - Pass the event to `scan_pragma_operator` and `scan_microsoft_pragma_operator` to store three operand positions.
  - Check two things: that `discard_pp_invocations` cannot drop nodes mid-scan, and the chain-storage sharing (`extends_last`).
  - Also check what `pos_curr_token` gives for a token from an expansion.
- **How it is shown:** `--list_preprocessing_events` (needs `INCLUDE_EDG_TEST_ATTRIBUTES`; `list_preprocessing_events`, `macro.c:1824`; called at `fe_wrapup.c:796`). Tests pin the lines with `//match_regex` plus recordings, so changing the line format touches every test with a pragma event. Update `ext_intf.rst` "Preprocessing Events" (line 5854) and `src/pending_changes/`.
- **Tests:** `tests/tests/changes/GH-pp-events*` (`.sft.cpp` and `-c.sft.c` pairs: base, chain, chain-limit, chain-shared, directives, ms, plus the attributes family and `preinclude/`).

**cerastes's driver today** (three lines):
1. `W/src/backend/pp_events.cpp:123` `accepted_pp_event` accepts an event only with a non-empty chain and all positions in platform files.
2. `W/src/driver/verify_main.cpp:872` calls `TwoReadings::check_pragma_operators` (`two_readings.cpp:1448`).
3. That calls `split_pragma_operator` (`two_readings.cpp:802`): in the annotated reading (0011 item 4), `_Pragma`, `(`, one literal and `)` must stand in one system file.

For the driver check to go, the back end must require all three operand positions to be platform positions. That keeps the refusal for a system header ending in `_Pragma (` [I].

## Part 3: the crashes

Blame shows no series commit on any of these ranges, so each needs `internal/edg_bugs/NNNN-*.md` (0035 is next after `W`'s 0034) and a branch from `edgcpp/main`, after reproducing there.

| Site | Cause | Fix | Test |
|---|---|---|---|
| `_Noreturn void f(void), g(void);`, `decl_spec.c:10811` | [R] the callback is re-run for each secondary declarator (`secondary_decls=TRUE`, 11914) but unlinks its `epk_noreturn` position on the first run (10815). The second walk runs off the list. | stop at NULL, or unlink only once; still set `does_not_return` on `g` | C fp test, C23 and also C11 (same code, [I]) |
| `int k([[gnu::noreturn]] int a);`, `attribute.c:8517` | [R] `gnu::noreturn` passes the first test (`is_gcc_attribute`), is `af_std`, and `entity` is cast to `a_routine_ptr` whatever its kind. `dps->first_decl` is FALSE by default. | `ap->family == af_std && entity_kind == iek_routine`; `get_func_type_for_attr` then diagnoses | fn test, C and C++ |
| `sizeof(int * [[gnu::noreturn]])`, same line | [I] a type is read as a routine. The branch taken (8530-8565) depends on overlaid bytes, probably ASLR-dependent pointer bytes rather than uninitialised memory. Confirm with ASan or valgrind. | same fix | same test |
| `using enum` with an attribute in a class, `class_decl.c:34383` | [R] attributes are scanned and unscanned at 34195-34203; the `using enum` path (34226-34231) never consumes them, so the assertion fails. | scan and diagnose them before `using_enum_declaration` | fn test. Namespace scope (`decls.c:21994`) seems to drop them silently [I]; settle the severity against gcc and clang. |

## Part 4: build and test

- **Test location:** `tests/tests/changes/GH-<name>.sft.cpp` or `.sft.c`, with `//type:`, `//options:` and `//remark:` headers. Keep `//match_regex:` where the harness reads it: `W/internal/pending/m5b/upstream-sections.md` says one after the description comment is ignored. A `.c` and a `.cpp` with one stem share recordings.
- **Recordings:** `.NAME.rto/default.N.1.txt` and `.matches.txt`, written with `edgy -W` (`edg-docker-test -W`). Cases excluded from the C++ generating back end add a line to `tests/expectations/edg_x86_64_cp/changes.log`.
- **With a change:** a `src/pending_changes/<name>.txt` entry (never edit `Changes`), and `doc/source/ext_intf.rst` for an interface change. Subject lines end `[GH #?]`, with no trailer.
- **IL changes:** I found no written checklist. By practice, update `il_def.h` and `il_display.c`, and check IL walk, write and read [I].

**M5b's machines** (from `W/internal/pending/m5b/s*/`):

| Session | Where | Timing |
|---|---|---|
| 1 | clang4 (runs U, M, T), 24 jobs | about 12-13 min per run |
| 2 | old computer (`192.168.1.167`), 8 jobs, six suites, two configurations (J2) | 45 min |
| 3 | this workstation in Docker (clang4 was taken), 14 jobs (T4) | about 15 min |

The harness runs do a clean build each time, so those times include it (from `run.sh`). I found no separate build time.

**Recipe files:**
- `W/internal/pending/m5b/s3/tools/run.sh` (and `s1/tools/run.sh`), written for clang4's `~/cerastes-m5b/edg-suites`.
- Beside them: `cmp_run.py`, `edgyrun.py`, `sft2.py` (one test without the harness), `pr.sh`, and `edgbuild.sh` (native clang-21 stock build, `linux-clang-debug`, 8 jobs, at most two at once).
- The Docker shim is only in `W/build/m5b/s1/tools/fork/box/shim/docker`, an untracked build directory, so copy it before it is cleaned.

**Image:** `ghcr.io/edgcpp/dev-env@sha256:1c1cf78d322b...`. `docker images` on this workstation now lists none, so it must be pulled again.