# edg-box, report 3: pass 1 at the interim tip 67a4eb8498, and the probe rows (on this workstation)

Marks: [R] run or read this session, [I] inferred. cerastes 5fc98301, worktree `.claude/worktrees/m5b-box`; `build/` at the pin
76cfd06573 (boot 2 min), `build/override/` at 67a4eb8498 from a `--shared` clone `$S/box/compiler` (the owner's clone unchanged).
8 jobs, `nice`, 16 GB; load stayed under 26. No golden/front-end `run_tests.py` (pass 2).

## Unexplained: nothing [R]
- No must-fail test would now verify: all 13,122 `.vpr` and maps are identical, pin to 67a4eb8498.
- No rejection vanished without a named commit. cerastes built against the tip with no patch.
- The pin's Viper is q1020's baseline (worktree name rewritten); my pin build reproduces the old computer's rejection
  record line for line (paths aside), 7,252 lines.

## This session's changes (tip1 088182e8b1 to tip2), the only differences that are not report 1's [R]
tip1's full outputs died with the old computer: compared as "what differs from the pin" in both builds (same files, same
lines for every shared one), and the two rejection records directly.

| What changes | Commit | `expect:` changes? |
|---|---|---|
| `lemma_reject_unanchored_hand_assert_{deprecated,extension}.c` (c23, c++20), `_extern_c.cpp`: EDG's `spec_only_not_alone` (#3656) for `cerastes-ghost`, same line (5 runs; their listings lose the routine) | `3cc9c9c876` | yes |
| `template_predicate_returns_int.cpp`: the listing gains `eok_bool_cast` in each instance's contract; same diagnostics | `250fb5d9c4` | no |
| Probes `m1-item2/a, a4, n2, n3, n7` and my `if_constexpr`: EDG #28 "statement cannot be interpreted" for `cerastes-ghost` | `6843491205` | - |
| `pp_value_wraps` (#3657) is a remark: nothing changes without `--diag_error` | `4af5462523` | - |

`a4`'s second error (the VLA bound) is gone only because the front end's error now stops the back end; that line alone is
still `cerastes-ghost`. 14 constant-evaluation contexts with ghost code (`box/probes-ce/`): all refused with both.

Totals pin to tip2: rejections 48 + 5 raw texts (38 numbers only), 8 + 5 runs; extra runs 2; listings 15; probes 14
(the 9 of report 1 + 5); walker oracle 136 goldens, 0 failed; configuration: identity lines, tree path, date.

## The probe rows [R] (patch `box/probe-rows.diff`; `CERASTES_PROBE` picks the rows; verify mode only)
Golden and front-end tests cannot change under a row (only `cerastes verify` is touched). Every row: all `.vpr` it writes
are identical to tip2's. Lists: `box/out/lists/<row>-rejections-changed.txt`, `rowP-refused.txt`; logs `box/out/logs/`.

| Row | Verified/error runs refused | Rejected runs that change (test files) |
|---|---|---|
| A (own-file attribute event, no IL entry, name not allowed) | 0 | 12 (8) |
| Pc (preprocessing event whose chain holds a `<cerastes.h>` macro) | 0 | 34 (21: the `pp_*` negatives) |
| I (`--diag_error=pp_value_wraps`) | 0 | 8 (5) |
| **Pc + A + I (the pin variant)** | **0** | 54 (34) = the union |
| P (any preprocessing event) | **2,126** | 502 (481) |
| P + A + I | 2,126 | 522 (494) = the union |

- **P cannot be the rule.** All 2,126 are C++-mode runs (2,077 of them `.c` files), refused by libc++'s own `_Pragma`
  (`_LIBCPP_DIAGNOSTIC_PUSH/POP` in `__type_traits/enable_if.h` and others): system headers only. C23 system headers raise
  no event. **No verified or `error` test has an event in an own or library file**: "refuse any own-file event" would flip
  none of them. Under P, 8 runs of documentation examples outside `rejections.py`'s directories also change.
- **Pc's files**: the 21 are already rejected; each gains the event's diagnostic (`events-rows.txt`).
- **A's files** (each already rejected; my diagnostic replaces the encoder's, which is skipped):
  `lemma_reject_local_attribute_alignas.c` (`alignas`), `reject_attribute.cpp` (`assume`), `reject_builtin_trap.c`,
  `reject_builtin_unreachable.c` (`noreturn` at the call), `reject_fallthrough_clang.c`, `reject_label_attribute.c`,
  `reject_label_attribute_unrecognized.c`, `vlibc/reject_reserved_underscore_exit_noreturn.c` (`noreturn`); probes
  `x745audit/r1.c*` (`edg::r_place`).
- **I's files**: `source_integer_{above_u64_in_if,above_u64_through_macro,from_2_63_in_if,wb_from_2_63_in_if}.c`,
  `_z_from_2_63_in_if.cpp`: EDG's `pp_value_wraps` for `cerastes-ambiguous_source_text` (their `expect:` lines would
  change). No system header raises it.

## The position question (row A), settled by listing 28,028 back-end runs (`box/out/lists/events-positions.txt`)
**Yes: every attribute of the source that the IL keeps has an event of the same name at its position** (2,605,645 entries,
0 exceptions, own, library and system). Not source attributes, and without event: the entries for `explicit`, for a
`using ns:` prefix and for empty GNU attributes (1,164, system headers only).
Events with no entry (the dropped ones): own files 236, system 5,639 (verify), 3,618 (walk mode).

**Two things the pin move's rule must handle (both change draft 8 / "Owed" 15):**
1. **"Position" must be the whole `a_source_position`** (`seq`, `column`, `orig_seq`, `orig_column`) and the name. In a
   macro's argument (`CERASTES_LEMMA(...)`) `seq`/`column` are the invocation's, shared by every attribute in it: matched
   on those two, the dropped `alignas(16)` of a lemma's local is hidden behind `cerastes::requires` and would be accepted.
   My first patch had this; the rows above are with the whole position.
2. **The front end's own `noreturn` raises events** (draft 8 says attributes it makes raise none): `__builtin_trap()`,
   `__builtin_unreachable()`, and a program's own declaration of `_Exit`. **A must-verify flip no test covers:** C++
   `extern "C" void _Exit(int);` and C `void _Exit(int);` reach Silicon today and row A refuses them
   (`box/probes-bi*/`; `exit`, `abort`, `quick_exit` are not affected). The allow-list must take `noreturn`, or the fork
   must not report its own (a fork question, yours).

## Run notes [R]
- Silicon ran on `reject_pragma_gcc_diagnostic.c` only (verified at the tip), by `rejections.py`/`rejtexts.py`: about 16
  short runs over tip2 and the rows. Everything else: the `silicon_timeout` hook or refused earlier.
- Other sessions' builds and tests ran beside mine (load 18 to 26 in the first hour). No reboot.

## State left
- This workstation: no process or unit of mine; worktree `m5b-box` (7 GB; sources reverted to clean, `build/override` still
  holds the probe binary: pass 2 rebuilds it); `$S/box/` (9 GB: `compiler` clone, `out/`, `scripts/`, `probes*/`).
- **The old computer (cannot be cleaned now):** `~/cerastes-lanes/m5b/` (about 22 GB: `base` at 5fc98301 with `build/` and
  `build/override/` (tip2), `compiler` at 67a4eb8498, `bundles/`), outputs under `base/build/m5b/s2/` (`pin-*`, `tip1-*`, a
  partial `tip2-*`). The unit `m5b-s2-tip2` does not survive a restart. Nothing else of mine; `~/cerastes-lanes/base` was
  only read.
- **clang4:** as in report 1 (lanes restored, no container, nothing running; fetched git objects in the two repositories).
