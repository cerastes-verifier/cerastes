# edg-backend-3: the whole-tree proof of p1 (Part P + Part N driver), and Audit N S2

**Verdict: the proof holds. No file and no refusal differs from the base beyond what the inverse gives back. S2 is mended; the driver self-test has 2321 checks.**

## The proof (base's tests, checkout `S/base-wt`; binaries `S/frozen/p1`; output `S/p1proof`)
| what | result |
|---|---|
| (a) `.vpr` and `.map` | 19893 in both trees: 19841 identical, **52 given back** by `unorder.py` (26 tests, two modes), 0 failed, none only on one side |
| (c) self-test files | 6216 in both: 6199 identical, **17 given back**, 0 failed, **14 new** (`po_*.vpr`), 0 only in base |
| (b) refusals | 7516 runs, 11141 record lines, 0 mismatches with the headers: tags and lines unchanged in all 7516, raw texts the same in all 7516 |

The 52 for lint-owner's Viper lint: `S/p1proof-vpr-restored.txt` (paths under `S/p1proof/vpr/`). The 17: `S/p1proof-st-restored.txt` (under `S/p1proof/st/`).

## How it was run, and a trap in `tools/proof.sh`
`proof.sh <name> <other checkout> <frozen>` would **not** have tested p1 in the refusals: `rejtexts.py` and `rejrecord.py`'s reruns take `<checkout>/build`, which in
`base-wt` is the base's binaries, so the comparison would have been base against base. I ran `S/p1proof.sh` instead (same four steps), with `S/p1shim` (cerastes and
cerastes-fe.sh naming `frozen/p1`) and `S/p1rejrecord.py`.
A frozen binary also reads some things only from the checkout it was built in, so three sets were run again, then the record rebuilt:
- 25 `.vpr` of the `vlibc_source_fixture` tests (first pass: "missing", `regen rc=1` in `p1proof/steps.txt`), regenerated from `p1-wt` (`regen_vpr.py --only`,
  25 of 25) and copied into `p1proof/vpr`;
- 32 refusal runs with that hook, from `p1-wt` (`S/p1proof-rejfix.py`);
- 296 front-end refusal runs, with `CERASTES_INCLUDE_DIR` = `p1-wt/include` (the shim first gave base-wt's, which the front end reports) (`S/p1proof-fefix.py`).
`tests/vlibc` and `include/cerastes.h` are identical in the base and p1. Comparison of refusals: `S/p1proof-cmprej.py` (cmprefusals.py's two tests, p1's paths
normalized as the base's). Times: self-test files 37 s, regeneration 1782 s, raw refusals 1293 s.

## Audit N, S2 and N1 (after p1's snapshot; no Viper, map or refusal is touched)
- `src/driver/selftest.cpp`: the auditor's six program lines (43 to 48) and two cases. Build under the lock, `cerastes --selftest`: **2321 checks passed**.
- Both weakenings killed, one failing check each, in scratch builds of `report.cpp` linked with the live objects (`S/eb3-mut/mut.py`, `id.log`, `function.log`):
  "one name, two ids" (the id dropped), "a row in a Viper function behind a C function" (`function` not a head). The binaries are removed.
- `internal/encoding.md` section 5: the sentence on the hooks. I added `system_fixture` and `include_evidence` in brackets: they are additive in `verify_main.cpp`
  just as `vlibc_source_fixture` is, so two names alone would have been incomplete.

## Not run
The Viper lint (lint-owner's), anything under `tests/` through the verifier, the script self-tests, check.sh. S1 and the other notes of Audit N are not mine.
To remove at cleanup: `S/n1-wt`, `S/p1shim`, `S/eb3-mut`.
