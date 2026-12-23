# edg-box, report 2: the wrong program, the first-declaration texts, Q's flips (07:20Z)

Marks: [R] run or read this session, [I] inferred. Report 1 (`edg-box-report-1.md`) holds the comparisons.

**Nothing of mine runs any more** (checked 07:18:27Z): the container `m5b-s1-edg` holds only its `sleep infinity`, no
process of mine is on the box or this workstation, 0 zombies. The container and the lane are kept. [R]

## 1. `lead-hole2` [R: `box/out/{base,tip}-hole2/`]
| Program | Pin | Tip e5e358c3a9 |
|---|---|---|
| `h1.c` (c23) | **verified** (exit 0) | refused (exit 2) |
| `h1.cpp` (c++20) | **verified** (exit 0) | refused (exit 2) |
| `h1_twin.c` | error `precondition` at L7 | the same |

The merge is not in this table: you ran it through Silicon (it verifies). Output at the tip:
```
"h1.c", line 4: error #cerastes-contract_not_after_parameters: "cerastes::requires" must be written directly after the parameter list
"h1.c", line 4: error #cerastes-contract_not_after_parameters: "cerastes::ensures" must be written directly after the parameter list
2 errors detected in the compilation of "h1.c".
"h1.cpp", line 4: (the same two)   2 errors detected in the compilation of "h1.cpp".
h1_twin.c:7: error: precondition: the precondition of `bb` may not hold
h1_twin.c:3: note: this is the requirement of `bb`
```

## 2. `GH-first-decl-clang-body-ok`, and cases 12 and 19 of `GH-first-decl`, with `cerastes::pure`
The two cases of `-body-ok` are word for word cases 12 and 19, so two programs (`box/probes/gh/gh_case{12,19}.cpp`),
through `build/override/cerastes-fe.sh --c++20` [R].

**Refused in cerastes's configuration, with the flag:**
```
gh_case12.cpp, line 4 (col. 14): error #1846: attribute "cerastes::pure" did not appear on original declaration
gh_case19.cpp, line 3 (col. 3):  error #1846: attribute "cerastes::pure" did not appear on original declaration
```
Each is the only error (exit 2). So cerastes's configuration (no deferral) refuses what EDG's `--no_parse_templates`
run accepts, as `internal/notes/m5b.md` owed item 6 said by reading.

Without the flag (the tip) both are refused too, for other reasons: `spec_call_in_code` and `pure_returns_void`. The
texts call the function from code and return `void`. The pin, the merge and the tip agree (`box/out/lists/gh-table.txt`).
The `z20..z24` texts with `cerastes::pure` give those two cerastes errors with and without the flag: EDG accepts them.

## 3. The probe row: Q's flips, in full
Patch: `box/probe-first-decl.diff` (`RAF_FIRST_DECLARATION` added to the `predicate` and `pure` rows of
`src/backend/register_attributes.cpp`), on the tip.

**No test and no page example changes.** [R] Probe row against the tip:
| What | Result |
|---|---|
| `.vpr` and `.map` (12904 pairs) | 0 differ |
| Rejections (5063 runs) and their raw texts | 0 differ |
| Rejected and front-end tests outside `rejections.py`'s directories (128) | 0 differ |
| Walker listings and diagnostics (9969 files) | 0 differ |
| Golden and front-end tests (607 files) | 1447 passed, 6 failed, 2 skipped: the same six as at the tip |
| Walker oracle | 136 goldens, 0 failed |
| The earlier probes | 0 differ |

The list of flips is empty. The pin move's must-fail tests for the flag therefore all have to be new (the two texts
above are not usable as they stand: they are refused without the flag too). That the patched binaries were the ones
run: `cerastes` and `cerastes-fe` have other checksums than the tip's, and #1846 appears only with them [R].

## The final tip 7ca74c058a
`git diff --stat e5e358c3a9 7ca74c058a -- src` is **not empty**: `attribute.h`, `decls.h`, `exprutil.h`, `il.c`, 26
insertions and 23 deletions. With all whitespace removed, the four files are identical at the two commits: rewrapped
comments and one declaration's indentation only [R]. The tip build stands for it; 7ca74c058a itself was not built.

## State left on the box [R]
- `~/cerastes-m5b/base`: cerastes 6444c041, `git status` clean (the patch is reverted); `build/` at the pin,
  `build/override/` rebuilt at e5e358c3a9 without the patch. Outputs under `build/m5b/`.
- `~/cerastes-m5b/compiler`: detached at e5e358c3a9, clean. `~/cerastes-m5b/` is 27 GB in all (with edg-fork-m's
  suites); 398 GB of disk free.
- Local copies: `build/m5b/s1/box/` (`scripts/`, `probes/`, `lists/`, `config/`, `out/`).
