# edg-backend (M4.7 session 1): the build, the baseline, the IL probes P94

Read first: `$S/briefings/common.md`. Role `edg-backend`: report `$S/edg-backend-report-<k>.md`, state
`$S/edg-backend-state.md`, scratch `$S/edg-backend/`. **Machine share: 3 verifier runs; builds `-j 8`** (another
agent's EDG build and session 10 share the 16 cores and 29 GB). Your files this session: `internal/il-inventory.md`
(P94's table) and `$S/`. You do not edit `src/` yet: Commit R's rewording of `encode.cpp` comes as a second briefing.

The order matters: other agents wait for step 1.

1. **The build of `$W`** (a fresh worktree: no submodules, no build). Submodules with `--reference` to a local clone so
   nothing large is fetched (`scripts/bootstrap.sh` has `ensure_submodules`; the main checkout's
   `.git/modules/third_party/*` are the references: reading them is fine). The pins: EDG `f6ef17b29e`, Silicon
   `6b540aa45e`, vlibc `3e4d20f`. Then `scripts/bootstrap.sh`. While it runs do step 3's part (e), which is reading
   only. When it is done and `build/cerastes`, `build/cerastes-fe`, `build/env.sh` and the Silicon jar are there, write
   `$S/BOOTSTRAP-DONE` with the binaries' sha256 sums. If the Silicon jar and Z3 are ready well before the rest, write
   `$S/SILICON-READY` with their paths (the S62 agent needs only those).
2. **The baseline** at `b22e7529`, from a side worktree `$S/base-wt` (`git -C $W worktree add --detach $S/base-wt
   b22e7529`), session 9's recipe: `internal/pending/m4.6/s9/briefings/edg-backend-base.md`, and
   `internal/pending/m4.6/s8/reports/edg-backend-base-report-1.md` for how it was done (replace `m4.6/s8` by `m4.7/s1`,
   the revision by `b22e7529`). Freeze into `$S/frozen/base/` (README last), outputs into `$S/base/`: the VIR self-test
   and its lint; the regeneration (`scripts/regen_vpr.py -j 3`) and the corpus lint; `scripts/rejections.py` and the raw
   outputs for `internal/pending/m4.5f5/s4/tools/rejtexts.py`. `$S/base/DONE` with counts and times when all are in.
   The lints are long (about 45 minutes, one JVM): let them run while you do step 3, and keep to your share in total.
3. **P94**, the plan's §2 table "P94", rows (a), (b), (c) and (e), (row (d) is session 4's: it needs the fork series).
   Probes and readers under `$S/p94/` (one small C file and its C++ twin per question, run through
   `scripts/cerastes-fe.sh --il_display`, or a small reader when the display does not show a field: read
   `src/backend/il_query.cpp`, `annotation_il.h` and the sites `internal/notes/m4.7.md` names). For each row answer
   with the outcome column's words: which branch holds, with the evidence (the probe file, the display lines). In
   particular:
   - (a) every position (parameter, automatic local, `static` local, global, member, element, result, a pointer to such
     a pointer), three spellings (`T *` with T a typedef of a function type; `R (*)(…)`; a typedef of the pointer
     itself), each declaration of a function that is declared twice (with the same and with different spellings), a
     typedef of a typedef; C (C23) and C++20. Does the pointer's type lead to a routine type through the typedef
     entity, so that a contract written on the typedef can be found from the unstripped type? Say exactly at which
     node. Does `seq_shape` (`enc:5956`) take any of them? (yes is a stop);
   - (b) also `s.cb(v)`, `(*s->cb)(v)`, `(**p)(v)`, `(p)(v)`, a call through a `K **`;
   - (c) also a designator under a cast to its own type and under `&*f` (they are refused forms: say how they look,
     so that a reader by positive identification refuses them), a `static` local's initializer, a structure's and an
     array's initializer list, and the null constants (`0`, `NULL`, `nullptr`, `(void *)0`) in each site;
   - (e) read the code: every reader of `edges_` and of the VIR call graph, with file, line, the point at which it
     runs relative to the last body read, and what it does with an entry; how an entry for a callee without a routine
     (the dispatcher) and one that counts for the implicit atoms only can be held; the exact place where the
     "completion point" of the plan's item 7 would go. List the readers completely (say how you searched): the audit of
     Part A attacks a reader this list misses. If one runs too early and neither moving it nor a pre-pass works within
     2 hours: stop.
   Write the table into `internal/il-inventory.md` in the style of its other P entries (a section "M4.7"; the last
   probes there show the form), short, with the details in your report.
4. Report 1 when P94 is in (do not wait for the lints), then finish the baseline and report 2.
