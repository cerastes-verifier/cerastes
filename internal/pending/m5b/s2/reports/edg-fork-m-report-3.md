# edg-fork-m, report 3 (2026-12-23 19:45Z): the fix-ups after the audits; run T2 held

## Outcome
- **`m5b-asm` = `65e4a530df7604ce9971ee3e7f0969f995d1a1de`** (`edb71fd4c7` + 8 commits; worktree clean). Builds, 0
  `warning:` lines. No trailer, no `cerastes` in an added line, `il.h`/`il_def.h` untouched [R].
- All items of the briefing are done except run T2. Item 1 is done another way than the auditor proposed.
- **Run T2 is held.** It had started (19:42:08Z); I stopped it at 19:43:40Z: process group and container
  `cerastes-edg-m5b-T2-2910892` killed, no process, container or zombie left on the old computer. Its partial directory
  is `runs/T2-stopped`; a later `run.sh T2` starts clean.
- `edg-fork-e` had not reported at 19:43Z; `cerastes-1021` was still `4af5462523`.

## Commits (`edb71fd4c7..65e4a530df`)
| commit | what | parent / itself |
|---|---|---|
| `4091c42a36` | P item 3: chains share storage; `GH-pp-events-chain-shared` (.c, .cpp) | behaviour-neutral: passes on both |
| `c96b514556` | P item 6: the getter tests the request in every configuration | no test: a source file cannot reach it |
| `3fb27fdc6d` | P items 2 and 4: `ext_intf.rst` (name-at-end clause and bullet; three Microsoft positions; `_Alignas` in C) | documents |
| `63e45670a4` | A item 5: in C++, `L: __attribute__((a)) [[ghost]];` is refused; case 28 | 28 is rc 0 / refused |
| `bbd41c17c2` | A item 7: computed `#include`, `#line __COUNTER__`, `--preinclude` | tests only: pass on both |
| `b3e7f1fae5` | the scan test's `require` line, in place of a comment line | |
| `fa0343b650` | I item 9: `p8.cpp` in `GH-predicate-instance-ok` | fails on `i/p2-bin` (false mismatch) / passes |
| `65e4a530df` | I item 8: the `ext_intf.rst` exception | documents |

## Item 1: why not the auditor's key, and the proof
The key (two parents, node count, base) never matches: `__COUNTER__` and `_Pragma` each make a node, so the count
differs between any two events [R: macro.c, the two `new_pp_invocation` sites]. Instead **every chain is still computed
in full**, and only the storage is shared: when the last chain is the beginning of the new one (no node of it left out,
no other node before its end), the new event uses the same array, an entry is written once, and an array that grows gets
double room. No event can show a chain other than the computed one. `macro.h` and `ext_intf.rst` say that the array is
read-only and only its first `n_invocations` entries are the event's.
- `internal_CC_2719.c` [R], events recorded and listed: 71 s, 1.77 GB before (loaded machine); listing to
  `/dev/null`: 34 s / 1.76 GB before, 32 s / 408 MB after (the time is printing 20 million entries). Recorded but not
  listed (throwaway build): 6.6 s, 408 MB; no events: 6.0 s, 399 MB.
- **Listings equal, old binary against new** (`m/fuzz/diff.py`, every event with its chain): 5,000 random programs
  (EC, CC, CX 1500 each, EG 500), 0 differ.
- **The auditor's fuzzer and oracle** on the new binary: EC, CC, CX 1500 seeds each, EG 600: 0 chain violations, 0
  count mismatches, 0 internal errors.
- **Lane P's generator** (`p/fuzz`): `fuzzm.py` 800 and `fuzzt.py` 800 seeds: 0. `fuzz.py` 1500: **1 violation** (seed
  1269), with the same output from the old binary, so not from this change. See below.
- The guard test fails 5 of 5 when the sharing is forced without the prefix check, and passes restored.

## One thing for you: the violation of `fuzz.py` seed 1269 (older than these fixes)
An event's chain can lack a macro that decides whether the event happens: with `#define SWALLOW(x)`, `#define ANN sep`,
`#define ID(x) SWALLOW x`, the line `int ID(ANN) (__COUNTER__) ;` has one `__COUNTER__` event with an **empty** chain,
and none when `ANN` is empty (it then swallows the parentheses) [R]. This is the documented first limit ("separate a
function-like macro's name from its `(`"), so I changed nothing. Two remarks: the chain rule's sentence ("every macro
whose expansion can have ... enabled the token ... is in the chain") reads stronger than that; and a reader of events
alone does not see it, the same reliance on the `-E` comparison as audit item 1 [I].

## Small points
- Item 8: the exception as worded in the briefing is too wide. `int g;` runs nothing, but `S g;` of a class with a
  constructor, no initializer, still makes the evaluation fail [R: audit-i `s/e.cpp` line 4]. The sentence says
  "without an initializer, and of a type that needs no construction".
- Item 5: an empty `__attribute__(())` there is refused too (fail closed). `case`/`default` were refused already [R].
- `GH-pp-events-preinclude` is a multi-file test (`changes/GH-pp-events-preinclude/test.mft.cpp`, `pre.h`); none lived
  under `changes/` before. The harness's walk takes it [R: edgtest `walk_test_directory`], but **the local runners do
  not**: checked by hand (cpfe, cpfe-cp, both modes, forced mode). Run T2 must show that it ran.

## End checks at `65e4a530df`
- All `GH-*` `.sft` files (218), `m/base-bin` against the tip, 1475 cases: only new or modified tests differ (31 files
  under cpfe, 30 under cpfe-cp). Failing under cpfe: `GH-spec-only-empty-decl-c` only (the runner). Under cpfe-cp,
  without a log line: that file and the scan test, which the harness now skips by `require` [I] (the runner ignores it).
- Forced mode, 38 `.sft` files and the multi-file test: 81 `fn`, 44 `fp` runs: 0 accepted `fn`, 0 refused `fp`, 0
  `match_regex` misses. Skipped: 5 Microsoft cases, the `rp` test.

## Next (when edg-fork-e has reported)
Merge `cerastes-1021` into `m5b-asm`; merge `cerastes-1021` into `cerastes-1021-fntype` (temporary worktree), and that
into `m5b-asm`; the checks above; run T2 (the old computer's `tree` gets the tip by a bundle); the recordings.

## Left
Nothing of mine is running, here or there. Kept: worktree `m5b-asm`, `m/asm/stock`, `m/fix/`, `m/fuzz/`.
