# Audit L2 (M4.5f3 session 4): the re-read of Part L's fix round (build `l2`), 30 minutes

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write nothing but notes and probes under
`build/m4.5f3/s4/audit-l2/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s4/auditor-report-3.md` (as well as handing it back). At most 3 verifier runs at a time.
Stop every process you start. Time box: 30 minutes (45 at most); lead with the verdict.

**Why:** Audit L (`build/m4.5f3/s4/auditor-report-2.md`, read it: finding 1 and §2) found that tokens written before
`CERASTES_LEMMA(...)` bound to the ghost attribute-declaration for cerastes and to the next real declaration for another
compiler (the macro and its `;` were nothing natively): `p/k/k01.c` verified and its native builds exited 2. **The owner's
fix (Q-s4-3):** `CERASTES_LEMMA(G)` now expands, in both readings, to a file-scope static assertion first (spelled per
language mode: `CERASTES_LEMMA_ANCHOR_` in `include/cerastes.h`), then, under cerastes only, `[[cerastes::ghost(G)]];`, so a
prefix binds to the static assertion in both readings (record 0074 item 13 as amended today). The same round fixed
Audit L's should-fix 2 (a lemma local in its own initializer), 3 (step 1 scans a lemma call's arguments), 4 (a) (a
lemma's clause notes at their own lines) and note 6 (the sweep's set of read routines filled where a lemma is
accepted), and wrote a marker line `// C/C++ lemma `<c_name>`` on a lemma's method for the lint. **The cap (the
advisor's, which the owner's answer carries): if you find another route of the prefix class (a token that binds to
different declarations in the two readings), the structural argument failed: report it as blocking; there is no
further patch round in this session.**

**What you read** (in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`,
detached at `refs/tmp/f3-s4-snap-l2b`, its `build/` holding `build/m4.5f3/s4/frozen/l2b/` (sha256 in its `SHA256` file; l2b = l2 plus a refusal-only fix in `encode.cpp`, report 3)):
`git diff refs/tmp/f3-s4-snap-l1 refs/tmp/f3-s4-snap-l2b -- src include internal/il-inventory.md`; the implementer's reports
`build/m4.5f3/s4/edg-backend-l4-report-1.md` and `-2.md` (the header's measurement per language mode, the proofs);
the test-mutator's `LemmaAnchorTests` in `scripts/test_run_tests.py` (`git diff refs/tmp/f3-s4-snap-l1 refs/tmp/f3-s4-snap-l2b --
scripts/test_run_tests.py`) and its report `build/m4.5f3/s4/test-mutator-l3-report-1.md`; record 0074 item 13.

**The attacks** (each with a program; `build/cerastes verify` in the audit worktree; gcc and clang with `-U__CERASTES__`
in C23 and C++20, and the other language modes the header supports):
1. **A prefix on the raw attribute spelling** (`__attribute__((constructor)) [[cerastes::ghost(void lem(...){...})]];`
   written without the macro, and with a raw `;` dropped or doubled): does any spelling still bind differently?
2. **A prefix through a wrapper macro or an include boundary** (`#define L(...) CERASTES_LEMMA(__VA_ARGS__)` with the
   prefix in or outside the wrapper; a prefix at the end of an included header and the lemma at the start of the
   including file; the lemma at the end of a header and a declaration after the `#include`).
3. **A pragma that binds to the next declaration** (`#pragma GCC visibility`, `#pragma pack`, `#pragma weak`,
   `#pragma redefine_extname`, `_Pragma` forms, OpenMP `declare` pragmas) written before the macro: does the next real
   declaration change natively while cerastes reads the lemma (or is the pragma refused in a verified file)?
4. The four fixes: each does what the report says and opens nothing (a lemma local's initializer that reads another
   local declared after it; a lemma call argument with every effect form; the clause positions in C and C++).
5. The anchor itself: a lemma program whose static assertion changes anything else cerastes reads (the walker listing,
   the IL of the next declaration, a C++ module or `export` context), or a language mode where the anchor is not a
   declaration that declares nothing.
Classify each finding blocking (a wrong verification, or a prefix-class route) / should-fix / note; mark each claim [R]
(seen in output you produced or code you read) or [I] (inferred); give each finding a program.
