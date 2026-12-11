# edg-backend (a fresh instance), M4.5f3 session 3: the preprocessor channel, round 5 (the last before Commit 5)

Read first: `build/m4.5f3/s3/briefings/common.md`; your predecessor's state `build/m4.5f3/s3/edg-backend-p3-state.md`
and reports `build/m4.5f3/s3/edg-backend-p3-report-1.md` and `-2.md` (the fixpoint over identifier formation; #1665 an
error by the driver; the attack script `build/m4.5f3/s3/edg-backend-p/attack.py` and the fuzzers under
`build/m4.5f3/s3/edg-backend-p/fuzz/`); record 0074 item 18, "The preprocessor channel"; **Audit G5's report
`build/m4.5f3/s3/auditor-report-8.md`** and its probes `build/m4.5f3/s3/audit-g5/` (s02_vaopt_raw_pragma.cpp, e03, e06,
e07, e08, r03). Cautions: **never run `scripts/format.sh`** (format with `. build/env.sh; "$CERASTES_CLANG_FORMAT" -i
<files>`). Your files: `src/backend`, `src/driver`, the build, `internal/encoding.md`. Machine share: 1 verifier run.
Report `build/m4.5f3/s3/edg-backend-p5-report-1.md`, state `build/m4.5f3/s3/edg-backend-p5-state.md`. Build through
`flock build/m4.5f3/build.lock cmake --build build/cmake`.

**The owner's decision (question Q-s3-8):** one more round, then Commit 5; whatever a later re-read finds is recorded
open and the precise rule (EDG reporting `__COUNTER__` expansion and `_Pragma` execution) becomes fork work for M5b.

**Audit G5's route:** a paste whose right operand is `__VA_OPT__(...)` raises no #1665 in EDG, and a paste that re-lexes
a C++ raw string literal (`X ## R"x(") _Pragma(...) ...)x"`: `XR`, an ordinary string `"x("`, then live tokens) runs a
`_Pragma` the scan read as string content. **Build, all fail closed:**
1. `pp_scan` treats every identifier run inside a **raw string literal's content** (any encoding prefix; in own files
   and in the replacement lists of every macro the fixpoint reaches) as a written identifier (a target there is
   refused) and as a pool piece; read UCNs there as in identifiers. Ordinary string and character literals stay as they
   are (the must-verify twins `tests/annotations/pp_*_in_comment_string.c` hold the words in ordinary strings).
2. A paste whose right operand is `__VA_OPT__` (`## __VA_OPT__`), in an own file or in a reachable macro's replacement
   list, is refused (the GNU `, ## __VA_ARGS__` form stays accepted: Audit G5 note 6's r01 twins must still verify).
   Say whether any other paste path in EDG skips #1665 (find the code path Audit G5 could not: `lexical.c` around
   18146, 18442, 18613, 18827) and close it the same way if so.
3. Correct the claims finding 2 lists (record text: send the corrected paragraph in your report; `internal/encoding.md`;
   the comments in `annotation_checks.cpp`, `pp_scan.h`), and name in "Open" whatever route you know the scan still
   does not model.
4. Extend the attack script and the fuzzers with raw-string and `__VA_OPT__` paste cases (Audit G5's finding 3).

**Proofs** (frozen build `build/m4.5f3/s3/frozen/g6/`; tell the orchestrator when cut; nobody else builds): Audit G5's
s02 (verify), e06 (walk, default options), e08 (walk, `--diag_warning=1665`) refused; every earlier audit probe still
refused, and the must-pass ones (r01's GNU comma paste, a raw string with harmless content) still pass; regen,
vprdiff, rejections, rejtexts against `build/m4.5f3/s3/p/run4/`, the front-end-only and walk sweep (`fe_diff.py`), the
VIR self-test, `--check-headers`, format. Hand back with the report.
