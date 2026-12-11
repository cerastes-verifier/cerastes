# Audit G3 (M4.5f3 session 3): second re-read of the preprocessor-channel fix, auditor report 6

Snapshot `12579b44` (`refs/tmp/f3-s3-snap-g2..refs/tmp/f3-s3-snap-g3 -- src internal`), audit worktree
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`, frozen g3 binaries (sha256 first 12:
cerastes 42986585b2d7, cerastes-fe 23f10645f07a; these match the implementer's report) [R]. Read-only, about 30 minutes,
at most one verifier run at a time, nothing left running. Probes and notes:
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s3/audit-g3/` (`v.sh <abs-file> <c23|c++20> [driver args]`,
the native driver is `main_f.c`, the native binaries are in `nat/`).

[R] = I read it in the code or saw it in output I produced. [I] = inferred.

## Verdict

**Blocking: 1. Should fix: 1. Notes: 3.**

Audit G2's three blocking findings and its BOM finding are closed for their programs. All of G2's probes are refused
by the g3 build in verify mode [R]. But the widening still has one route. **A macro name that the program spells by
`##`, instead of writing it, is seen by neither the taint check nor the piece pool.** Three programs get `verified`
while their native builds break the `ensures`: a glibc `_Pragma` macro, a `-D` macro and glibc's `__REPB_PREFIX`.

## Findings

1. **blocking: a pasted macro name carries either target past the scan.**
   - Where:
     - `src/backend/annotation_checks.cpp:2165` refuses a tainted name only when it is written as an identifier.
     - `:2171-2174` fills `macro_names` only from written identifiers.
     - `:2188-2213` starts the pool walk only at those names.
     - `:2214-2229` spells only the two targets by paste, not tainted names.
   - A name produced by `CAT(a, b) a##b` (or by glibc's own `__CONCAT`) is rescanned and expanded by the front end. Two consequences:
     - Its expansion is never refused.
     - Its replacement list never enters the pool.
   - Probe `audit-g3/p01_paste_name_cdefs.c`:
     ```c
     #include <sys/cdefs.h>
     #define CAT(a, b) a##b
     ...  CERASTES_GHOST(int g = 0 CAT(__glibc_macro_, warning1)(push_macro("N")));
     #undef N / #define N 2
     ...  CERASTES_GHOST(int h = 0 CAT(__glibc_macro_, warning1)(pop_macro("N")));  return N;   // ensures r == 1
     ```
     - `cerastes verify`: **verified**, exit 0, in both `--std=c23` and `--std=c++20` [R].
     - gcc-16 -std=c23, clang-21 -std=c23 and g++-16 -std=c++20: `f() = 2` [R].
   - Probe `p02_paste_name_cmdline.c` writes `CAT(XY, ZW)` in a ghost and in code.
     - `cerastes verify --std=c23 -DXYZW=__COUNTER__`: **verified** [R].
     - gcc-16 and clang-21 with the same `-D`: `f() = 0` [R].
   - Probe `p03_paste_name_regex.c`: `CAT(__REPB_, PREFIX)(COUNTER__)` (regex.h, C).
     - `cerastes verify --std=c23`: **verified** [R].
     - gcc-16 and clang-21: `f() = 0` [R].
     - Audit G2's `d03` writes `__REPB_PREFIX` directly and is refused. Here the name is pasted, so the `__` of its list never enters the pool.
   - Walk mode does not refuse it either: `w02_paste_name_walk.c` exits 0 [R].
   - Fix (one way): use the paste DP to spell the name of every tainted macro, and the name of every macro whose list holds a piece, as well as the two targets. Pieces are then identifiers that are substrings of any of those names. A spelled macro joins `macro_names` (so its list is added to the pool). Iterate to a fixpoint. Pin p01 to p03.

2. **should fix: record 0074 item 18 "As built" overstates what is closed.**
   - (b) says a target spellable by pasting is refused, with the pool taken from "the macros the program names". Finding 1 shows that a macro reached by a pasted name is outside that pool. The "Open" list names no such route, so as written it implies the channel is closed.
   - (a) says the name of any tainted macro is refused "at each place it is written". As built (`:2047-2061`, `:2165`), a name all of whose reaching definitions are in own files is exempt at its uses; only its definition is refused. I found no hole there: every chain of own definitions ends at a target, or at a non-own tainted name written in an own file, and the scan refuses both [I, from the code]. The sentence should say so.
   - (b) also says the refusal is "at its first use". For a piece that comes from a macro's list, the place is the *last* written use of the macro: `work` is a stack, and `visited` drops the earlier entries. Audit G2's `d03` is refused at line 8, not at the ghost on line 7 [R]. This is cosmetic, but the record or the walk should change.

3. **note: a benign own redefinition of a tainted system macro is refused (fail closed).**
   - `w01_own_redef_of_system.c`: `#undef __glibc_macro_warning1` / `#define __glibc_macro_warning1(m) 0` / a use. It is refused at lines 2, 3 and 4 [R, walk mode].
   - This is consistent with "every definition of a name counts". The record covers `#define` lines but does not mention `#undef`.

4. **note: the pool also takes a function-like macro's parameter names.** `m->text` includes `(params)`, so `a`, `r`, `m` and the like enter the pool. This can only over-refuse [I]. The corpus showed none (below).

5. **note: the remaining routes in the briefing, as far as I checked.**
   - A redefinition between uses: the closure and `bodies` take the union of every definition of a name, so the closure is order-independent and conservative [R: `:2116-2120`, `:2030-2045`].
   - A definition the IL's list does not keep: EDG makes one IL entry per definition it does not discard, including predefined and command-line ones [R: `third_party/edg/src/macro.c:10100-10107`, `:10776-10779`]. A discarded redefinition leaves the earlier entry, which is in effect [I]. `push_macro`/`pop_macro` restore a definition whose entry is already in the list [I, not probed].
   - `__VA_OPT__`, a piece passed as a function-like macro's argument, `defined(...)`, `__has_include` and include guards add no route beyond finding 1. Their tokens are in own files (scanned), or in lists (taken in), or they do not expand [I, not probed].
   - The pinned headers hold no `__COUNTER__`: grep of `/usr/include` and `/usr/lib/llvm-21/include/c++/v1`, no hit [R].

## Reproduced [R]
- Frozen g3 hashes.
- Every Audit G2 probe, rerun on g3 (`audit-g3/g2rerun.txt`):
  - d01 (c23, c++20, `-DCTR=__COUNTER__`): refused at L6 and L7.
  - d01b (both modes, `-DPUSH/-DPOP`): refused at L7 and L10.
  - d02 (both modes) and d02b: refused at L7 and L10 (`__glibc_macro_warning1`).
  - d03 c23: refused (at L8).
  - d03 c++20 and d03b: stopped by EDG (`COUNTER__` undefined).
  - d07 (both modes): refused at L1.
  - d06: EDG error.
  - d05 (`/dev/stdin`): exit 2.
  - d04 (`#ifdef __CERASTES__`) still verifies, by design.
- The implementer's `attack.py`: copied to `audit-g3/attack.py`, retargeted only in its ROOT (audit worktree, frozen g3 `cerastes-fe`) and its output directory. 110 runs (60 cases, both modes where listed), **0 failures** (`audit-g3/attack.txt`).
- The implementer's corpus evidence on disk (`p/run2/`):
  - regen: 10390 expected, 10390 written, 0 missing.
  - vprdiff: 10388 identical, 0 differences.
  - The rejections log adds only new `pp_*` tests.
  - That is how "no existing program newly refused" was measured: every expected `.vpr` is still produced, and no earlier rejection row changed.
  - Its base is `p/run1` (g2), not the pre-scan tree; that chain is round 1's evidence, which I did not recheck [I].

## Not reproduced
- I did not rerun regen_vpr, vprdiff, rejections.py, rejtexts.py, the self-test or the differential fuzz. I read only their logs.
- I did not regenerate test outcomes myself.
- I did not probe `push_macro`/`pop_macro` of a list entry, `__VA_OPT__`, `defined` or `__has_include`. What would settle each: a probe like p01 with the construct in place of `CAT`.
