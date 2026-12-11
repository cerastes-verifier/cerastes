# edg-backend (a fresh instance), M4.5f3 session 3: the preprocessor channel, round 3 (Audit G3's blocking finding)

Read first: `build/m4.5f3/s3/briefings/common.md`; your predecessor's state `build/m4.5f3/s3/edg-backend-p-state.md` and
reports `build/m4.5f3/s3/edg-backend-p-report-1.md` and `-2.md` (the design: `src/backend/pp_scan.cpp`, the R4d section
of `src/backend/annotation_checks.cpp`, `check_preprocessor_operators`; its attack script and fuzz under
`build/m4.5f3/s3/edg-backend-p/`); record 0074 item 18, "The preprocessor channel" (the rule, its as-built text);
Audit G3's report `build/m4.5f3/s3/auditor-report-6.md` and probes `build/m4.5f3/s3/audit-g3/` (`v.sh <abs-file>
<c23|c++20> [driver args]`). Cautions: **never run `scripts/format.sh`** (format your files with `. build/env.sh;
"$CERASTES_CLANG_FORMAT" -i <files>`). Your files: `src/backend`, `src/driver`, the build, `internal/encoding.md`.
Machine share: 1 verifier run. Report `build/m4.5f3/s3/edg-backend-p3-report-1.md`, state
`build/m4.5f3/s3/edg-backend-p3-state.md`. Build through `flock build/m4.5f3/build.lock cmake --build build/cmake`.

**Why a third round.** Each round so far closed the routes found and the next audit found another: the scan
approximates the preprocessor's identifier formation, and each gap was a way to form a name the approximation did not
model. Audit G3: a macro NAME formed by pasting (`CAT(__glibc_macro_, warning1)(push_macro("N"))`, `CAT(XY, ZW)` with
`-DXYZW=__COUNTER__`, `CAT(__REPB_, PREFIX)(COUNTER__)`) is neither refused nor followed into the pool. **Close the
class, not the instance:** compute, as a fixpoint, an over-approximation of every identifier the preprocessor can
form from the program's own files:
- `Names` starts as every identifier of the own files; the piece pool starts as `Names`.
- A macro (any origin: own, system, command line, predefined; every definition the IL keeps) is **reachable** when its
  name is in `Names` or is a concatenation of two or more pool tokens (repetition allowed: pastes nest). A reachable
  macro adds every identifier of its replacement list (parameters' names may be skipped) to the pool, and its name to
  `Names`. Repeat until nothing changes.
- A **target** (`__COUNTER__`, `_Pragma`, and every tainted macro's name) is formable when it is in `Names` or is a
  concatenation of two or more pool tokens. Any formable target refuses the program (at the first own-file place
  that contributes to it, or at the file's first line if none can be named: the message says why), except the existing
  exemption for a tainted name all of whose reaching definitions are own (their definitions are already refused).
Keep the existing token scan as it is. Say what over-refusal this costs on the corpus (it must refuse no existing
test: the proofs below), and name any identifier-forming route the fixpoint still does not model (stringizing does not
form identifiers; say whether `__VA_OPT__`, UCN spellings or anything else does). Also take Audit G3's should-fix 2
(b)'s cosmetic point if it is one line (the refusal at the first use), and its note 4 (skip function-like macros'
parameter names in the pool) if harmless.

**Proofs** (frozen build `build/m4.5f3/s3/frozen/g4/`, tell the orchestrator when cut; nobody else builds): Audit G3's
probes p01, p02 (with its `-D`), p03, w02 refused, and every Audit G2 and Audit G probe still refused; your
predecessor's attack script and fuzz (extend both with name-pasting cases); `regen_vpr.py` against
`build/m4.5f3/s3/p/run2/` (no file newly missing: no existing program newly refused), `vprdiff`, `rejections.py` and
`rejtexts.py` against `p/run2` (only new pins), the VIR self-test, `run_tests.py --check-headers`, format. Then write
the record's new as-built text for item 18 (send it in your report; the orchestrator files it) and hand back.
